## [2.2.2](https://github.com/Philipp-IoT/lcdclock/compare/v2.2.1...v2.2.2) (2026-12-28)

### Bug Fixes

* Only read network info if connected to prevent crash due to uninitilized resource ([fe063de](https://github.com/Philipp-IoT/lcdclock/commit/fe063dec0f6fae536536324c49e30a5209472b6f))

## [2.2.1](https://github.com/Philipp-IoT/lcdclock/compare/v2.2.0...v2.2.1) (2026-12-23)

### Bug Fixes

* Protect QR payload to prevent data race ([f4fa175](https://github.com/Philipp-IoT/lcdclock/commit/f4fa1759eda63e8de7c24f1713c1a77e4fba60b5))

### Performance Improvements

* Render QR code into the shared image buffer ([99116f9](https://github.com/Philipp-IoT/lcdclock/commit/99116f917a13bdbb95ab642503066c532a81c7c6))

# [2.2.0](https://github.com/Philipp-IoT/lcdclock/compare/v2.1.1...v2.2.0) (2026-12-23)

### Features

* Add button for status and wifi reset ([8ebaed1](https://github.com/Philipp-IoT/lcdclock/commit/8ebaed118b298d08d199575ff1487edb6f33ae4d))

## [2.1.1](https://github.com/Philipp-IoT/lcdclock/compare/v2.1.0...v2.1.1) (2026-12-23)

### Performance Improvements

* Disable unused features ([4a17243](https://github.com/Philipp-IoT/lcdclock/commit/4a172431536b90a3ac6fc1a3276532368c29b98f))

# [2.1.0](https://github.com/Philipp-IoT/lcdclock/compare/v2.0.1...v2.1.0) (2026-12-23)

### Features

* Status screen at start ([e440b9e](https://github.com/Philipp-IoT/lcdclock/commit/e440b9ea2e8b9862bbbea5b2ae4dfb62a6eb5941))

## [2.0.1](https://github.com/Philipp-IoT/lcdclock/compare/v2.0.0...v2.0.1) (2026-12-23)

### Bug Fixes

* Reuse decoded display image buffer ([6de5c37](https://github.com/Philipp-IoT/lcdclock/commit/6de5c37c4c95b3f3c86ebf441e2a1f8eafb602d9))

# [2.0.0](https://github.com/Philipp-IoT/lcdclock/compare/v1.0.1...v2.0.0) (2026-12-23)

* feat!: Migrate OTA partition layout ([80354e0](https://github.com/Philipp-IoT/lcdclock/commit/80354e0535bdc704c28bdc789987ab0b5e290215))

### Features

* Add OTA client component ([37e81aa](https://github.com/Philipp-IoT/lcdclock/commit/37e81aaa98f4431df6abac14a99a1943e5f9f314))
* Integrate OTA checks into application ([bb0d783](https://github.com/Philipp-IoT/lcdclock/commit/bb0d78393375a501349c82f3f4f04e4bdde1f56b))

### BREAKING CHANGES

* The NVS, otadata, and phy_init offsets change.
  Perform a full flash with the new partition table; provisioning and
  OTA state from the previous layout are not preserved.

## [1.0.1](https://github.com/Philipp-IoT/lcdclock/compare/v1.0.0...v1.0.1) (2026-12-22)

### Bug Fixes

* Build and upload published release ([3d3ebe7](https://github.com/Philipp-IoT/lcdclock/commit/3d3ebe7053d81ea0d288470bc0ebdee67326a20c))
* Seperate release ([c9dde6f](https://github.com/Philipp-IoT/lcdclock/commit/c9dde6fa0e63761fcdac90fdaf7323066057f7eb))

# 1.0.0 (2026-12-22)

### Bug Fixes

* Migrate to IDF 6 ([22da2d8](https://github.com/Philipp-IoT/lcdclock/commit/22da2d85431b32dd5e704fa767ce22c31fcb2bdf))
* Remove generated sdkconfig from repo and extracted all necessary changes to defaults file ([e5f4b63](https://github.com/Philipp-IoT/lcdclock/commit/e5f4b6378ff3934cf58a3baf62c60ad8e0727190))
* Resolve partial initialization ([0a1325d](https://github.com/Philipp-IoT/lcdclock/commit/0a1325df047ad9a48d93621632ebb456dea1112c))

### Features

* Add sem ver ([a1887cd](https://github.com/Philipp-IoT/lcdclock/commit/a1887cde6ee1fc60e7dc830c7ae0b13b6298f3a8))
* Attach binary to release ([4bba014](https://github.com/Philipp-IoT/lcdclock/commit/4bba014917e2275343a851467d978fe05a84343b))
* Compress images using zlib ([5ca54b5](https://github.com/Philipp-IoT/lcdclock/commit/5ca54b5204bf74495a9a52aa33ff6dfdb2b2f078))
