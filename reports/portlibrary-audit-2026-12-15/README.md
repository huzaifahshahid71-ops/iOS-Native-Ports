# PortLibrary audit — working data and tools

Inputs and scripts used to produce `catalog/ports.json` (`portlibrary_audit`, `upstream_repositories`) and `reports/portlibrary-audit-2026-12-15.md`.

- `inventory.psv` — the 205 website listings: `title|platform|subtitle|slug|tag`.
- `details.psv` — one row per listed version, extracted from each `/port/<slug>/` page: `slug|version|repos|developer|technique|version|min_ios|arch|devices|license_claim|notes`. Values are PortLibrary/developer claims.
- `refs_status.txt` — `git ls-remote` result for repositories referenced from upstream READMEs.
- `readme_originals.txt` — README phrases ("fork of", "based on" …) that name an original upstream.
- `inspect_repo.sh` — per-repository inspection (ls-remote, blob-less shallow clone, raw reads of license/README/build files). Never builds or executes upstream code.
- `analyze.py`, `build_catalog.py`, `build_report.py` — evidence analysis and catalogue/report generation (run with `python3 -I`).

To refresh: run `inspect_repo.sh <url> <metadir>` for each repository, then `analyze.py <metadir> upstream.json`, `build_catalog.py <workdir> catalog/ports.json` (on a clean checkout of the file), and `build_report.py`.
