include $(TOPDIR)/rules.mk

PKG_NAME:=cert-fetch
PKG_VERSION:=1.0
PKG_RELEASE:=1

PKG_MAINTAINER:=Shubham Vishwakarma <shubhamvis98@fossfrog.in>
PKG_LICENSE:=MIT

include $(INCLUDE_DIR)/package.mk

define Package/cert-fetch
  SECTION:=net
  CATEGORY:=Network
  TITLE:=Fetch and install device certificate from remote server
  DEPENDS:=+libc +wget-ssl +tar
endef

define Package/cert-fetch/description
  Checks for /etc/ucentral/cert.pem on boot. If absent, downloads a
  per-device certificate archive named after the device's UCI hostname
  from a remote HTTPS server, extracts it to /certificates, and reboots.
endef

define Build/Compile
	$(TARGET_CC) $(TARGET_CFLAGS) $(TARGET_LDFLAGS) \
		-o $(PKG_BUILD_DIR)/cert-fetch \
		$(CURDIR)/src/cert-fetch.c
endef

define Package/cert-fetch/install
	$(INSTALL_DIR) $(1)/usr/bin
	$(INSTALL_BIN) $(PKG_BUILD_DIR)/cert-fetch $(1)/usr/bin/cert-fetch

	$(INSTALL_DIR) $(1)/etc/init.d
	$(INSTALL_BIN) ./files/cert-fetch.init $(1)/etc/init.d/cert-fetch
endef

$(eval $(call BuildPackage,cert-fetch))
