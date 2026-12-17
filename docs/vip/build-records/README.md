# Historical build records

These are portable copies of the pre-existing local manifests. Original files,
source snapshot TAR, patches, firmware binaries, linker maps and logs remain
unchanged in the original local archives. User-directory prefixes in the two
manifest copies are replaced with `${WINDOWS_CHECKOUT}` or `${BUILD_HOME}`.
Their original manifest SHA-256 values are recorded alongside the copies.

- [Marker-enabled and marker-disabled build](gpio-timing.json): 1,528 tests /
  102 executables, build options, dependency pins, image hashes and limitations.
- [Uninstrumented NXP baseline](baseline-MR_VMU_TROPIC.json): two historical clean
  builds and reproducibility checks.
- [Source file hashes](source-snapshot.json): the snapshot later committed as
  `86d7cd376`. Original `tracked` flags describe its pre-commit working tree.
- [Separate November 12 package](historical-package.json): archive identity,
  different source/toolchain and local availability.

Values such as `flashed: false`, `pushed: false`, `norevision` and uncommitted-source
descriptions refer to preparation of those historical records. They are not the
current synchronization status and do not identify a later scope capture.
The December cleanup re-ran the 1,528 tests, static checks and enabled hardware
build in isolated output directories. Build artifacts are not raw measurements.

Verify this directory with `sha256sum -c SHA256SUMS`. This README is added after
the historical record checksums and is not an input to those records.
