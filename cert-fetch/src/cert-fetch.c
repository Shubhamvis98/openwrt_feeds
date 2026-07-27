#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>
#include <sys/stat.h>

#define CERT_PATH     "/etc/ucentral/cert.pem"
#define CERT_DIR      "/certificates"
#define BASE_URL      "https://HOST/?cert="
#define POLL_INTERVAL 60

/* Run a shell command and capture a single trimmed line of stdout */
static int run_capture(const char *cmd, char *out, size_t out_size) {
	FILE *fp = popen(cmd, "r");
	if (!fp) {
		perror("popen");
		return -1;
	}
	if (!fgets(out, out_size, fp)) {
		pclose(fp);
		return -1;
	}
	pclose(fp);

	/* strip trailing newline */
	size_t len = strlen(out);
	while (len > 0 && (out[len - 1] == '\n' || out[len - 1] == '\r')) {
		out[--len] = '\0';
	}
	return 0;
}

/*
* Attempt one fetch-and-extract cycle.
* Returns 0 on success (cert extracted, about to reboot),
* non-zero if this attempt failed and should be retried later.
*/
static int try_fetch_once(void) {
	struct stat st;

	/* Get hostname via uci */
	char hostname[256] = {0};
	if (run_capture("uci get system.@system[0].hostname 2>/dev/null",
					hostname, sizeof(hostname)) != 0 || hostname[0] == '\0') {
		fprintf(stderr, "Failed to read hostname via uci\n");
		return 1;
	}

	for (char *p = hostname; *p; p++) {
    	*p = (char)toupper((unsigned char)*p);
	}
	
	printf("Hostname: %s\n", hostname);

	/* Build the download URL */
	char url[512];
	int n = snprintf(url, sizeof(url), "%s%s", BASE_URL, hostname);
	if (n < 0 || (size_t)n >= sizeof(url)) {
		fprintf(stderr, "URL too long\n");
		return 1;
	}
	printf("Download URL: %s\n", url);

	/* Make sure destination directory exists */
	char mkdir_cmd[64];
	snprintf(mkdir_cmd, sizeof(mkdir_cmd), "mkdir -p %s", CERT_DIR);
	if (system(mkdir_cmd) != 0) {
		fprintf(stderr, "Failed to create %s\n", CERT_DIR);
		return 1;
	}

	/* Download the tar file using wget (BusyBox-compatible flags) */
	char tar_path[300];
	snprintf(tar_path, sizeof(tar_path), "%s/certs.tar", CERT_DIR);

	char download_cmd[1024];
	n = snprintf(download_cmd, sizeof(download_cmd),
				"wget -q -O %s '%s'", tar_path, url);
	if (n < 0 || (size_t)n >= sizeof(download_cmd)) {
		fprintf(stderr, "Download command too long\n");
		return 1;
	}

	if (system(download_cmd) != 0) {
		fprintf(stderr, "Failed to download %s\n", url);
		remove(tar_path);
		return 1;
	}

	/* Sanity check: make sure the downloaded file isn't empty (e.g. 404 page) */
	if (stat(tar_path, &st) != 0 || st.st_size == 0) {
		fprintf(stderr, "Downloaded file missing or empty\n");
		remove(tar_path);
		return 1;
	}

	/* Extract the tar file into /certificates (BusyBox tar compatible flags) */
	char extract_cmd[512];
	snprintf(extract_cmd, sizeof(extract_cmd),
			"tar -xf %s -C %s", tar_path, CERT_DIR);

	if (system(extract_cmd) != 0) {
		fprintf(stderr, "Failed to extract %s\n", tar_path);
		return 1;
	}

	/* Remove the tar archive after extraction */
	remove(tar_path);

	printf("Certificates extracted to %s.\n", CERT_DIR);
	return 0;
}

int main(void) {
	struct stat st;

	for (;;) {
		/* If cert already exists (placed by this program or some other
		* mechanism), we're done. */
		if (stat(CERT_PATH, &st) == 0) {
			printf("Certificate present at %s.\n", CERT_PATH);
			break;
		}

		if (try_fetch_once() == 0) {
			printf("Rebooting...\n");
			sleep(1);
			fflush(stdout);
			sync();
			sleep(1);
			if (system("firstboot -y") != 0) {
				fprintf(stderr, "firstboot failed\n");
				continue;
			}

			sync();
			system("reboot -d 10");

			return 0;
		}

		printf("Retrying in %d seconds...\n", POLL_INTERVAL);
		fflush(stdout);
		sleep(POLL_INTERVAL);
	}

	return 0;
}
