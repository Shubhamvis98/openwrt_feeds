# Copyright (C) 2026 Shubham Vishwakarma <shubhamvis98@fossfrog.in>

include $(TOPDIR)/rules.mk

PKG_NAME:=modem-leds-silbo-rv04v2
PKG_VERSION:=1.0
PKG_RELEASE:=1

include $(INCLUDE_DIR)/package.mk

define Package/modem-leds-silbo-rv04v2
  SECTION:=fossfrog
  CATEGORY:=fossfrog
  TITLE:=modem SIM and signal LEDs for SILBO RV04v2
  MAINTAINER:=Shubham Vishwakarma <shubhamvis98@fossfrog.in>
  DEPENDS:=+comgt
  PKGARCH:=all
endef

define Package/modem-leds-silbo-rv04v2/description
 Show the SIM status and signal strength of both modems on the LEDs of the
 SILBO RV04v2
endef

define Build/Compile

endef

define Package/modem-leds-silbo-rv04v2/install
	$(CP) ./files/* $(1)/
	chmod +x $(1)/etc/init.d/modem-leds
	chmod +x $(1)/usr/bin/modem-leds
endef

$(eval $(call BuildPackage,modem-leds-silbo-rv04v2))
