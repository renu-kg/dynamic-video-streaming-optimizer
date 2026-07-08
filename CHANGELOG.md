# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [1.0.0] - 2026-07-08

### Added
- Created professional directory structure with `src/` and `docs/` folders.
- Added structured documentation including system requirements and project report PDFs under `docs/`.
- Created cross-platform `Makefile` supporting compilation and cleanup.
- Created `LICENSE` (MIT), `CONTRIBUTING.md`, `CODE_OF_CONDUCT.md`, and `CHANGELOG.md` files.

### Changed
- Refactored core CLI inputs to utilize robust input validation loops that clear the standard input buffer, preventing infinite menu-hang loops.
- Implemented standard limits from `<limits.h>` to replace magic bounds and safeguard against integer overflow.
- Refactored averages calculations to utilize double-precision and introduced math epsilon boundary checks (`fabs() < 1e-9`) for safer floating-point comparisons.
- Cleaned up compile-time binaries and temporary configurations from the workspace.
