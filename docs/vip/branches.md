# Branch and commit guide

Inventory: 17 December 2026. Source links are immutable experiment identities;
later documentation commits do not change the underlying firmware.

| Branch / reference | Audited commit | Purpose |
| --- | --- | --- |
| `master` | [`b2fdc296ec446a97d832b1526c30c0d31ba684fc`](https://github.com/pdarlin/betaflight/tree/b2fdc296ec446a97d832b1526c30c0d31ba684fc) | Existing fork default. Clean baseline source, now with project navigation. No experimental merge. |
| `imxrt-platform` | [`f3fb13cb329b5dfdd539c46c1f978af75fd7b8c4`](https://github.com/pdarlin/betaflight/tree/f3fb13cb329b5dfdd539c46c1f978af75fd7b8c4) | Peter van der Perk's NXP platform development and FlexIO decoder tests. Parent of Pierson's GPIO commit. Local historical branch is published to Pierson's fork without adopting later upstream changes. |
| `tropic-gpio-timing` | [`86d7cd376e9aa171618bbd77d42201c2257d52d7`](https://github.com/pdarlin/betaflight/tree/86d7cd376e9aa171618bbd77d42201c2257d52d7) | Pierson's two GPIO markers, fault/ownership handling and host tests on `f3fb13cb3`. Use for hardware timing development. |
| `archive/fall-2026-wsl-gpio-snapshot` | [`602a75c85e0b56a7e730146e439353a900edd2f4`](https://github.com/pdarlin/betaflight/tree/602a75c85e0b56a7e730146e439353a900edd2f4) | Recovery commit of the formerly dirty WSL build mirror. Its entire tree equals `86d7cd376`; separate metadata preserves the archive operation without changing the experiment branch. |
| Historical November 12 package | `e1d8d27f59fa166bd637f59d465437212cdc9cdd` | Separate uninstrumented PR-based package built with GCC 15.2.1, board config `43f9df5`. Not the `f3fb13cb3` / GCC 13.3.1 instrumentation build. Do not substitute one image for another. |
| `docs/fall-2026-navigation` | New documentation branch from fork `master` | Documentation also applied to `tropic-gpio-timing` without changing experimental source. |

The remote named `origin` in the existing local checkout belongs to
**PetervdPerk/betaflight**. Pierson's fork is **`myfork`**. Use explicit destination
refspecs; do not push to `origin`. The December fetch showed an upstream rewrite
of `origin/imxrt-platform` from `f3fb13cb3` to `8f7435b04`. The old local branch,
its history, and pre-fetch refs are retained. No upstream rewrite was copied onto
Pierson's experimental branch.

Other fetched Peter branches (`bmm350-non-blocking-read`,
`bmp5xx-non-blocking-read`, `icm456xx-exti-fallback`, `imx95-navq95-pr`) are
upstream investigations, not evidence of completed PURT experiments. They remain
accessible locally; they are not republished as Pierson's work.

Safety refs are under `refs/backups/fall-2026-20261217/`. The WSL instrumented
checkout initially retained an uncommitted 15-file mirror of the published GPIO
commit. Every file was compared with `86d7cd376` after LF normalization, then
committed on the new archive branch. Git confirmed that the complete archive tree
equals `86d7cd376`. Its original patch and untracked files are also retained locally.
The WSL checkout is now clean on the archive branch; its original branch remains.

For Spring 2027, branch from `tropic-gpio-timing` for new timing work. Use pinned
`f3fb13cb3` for a marker-disabled NXP reference. Keep a separate branch for any
future gyro-ODR, DMA, FIFO or scheduler change and retain the original captures.
