# AltStore Classic Validation Report

**Status:** 0  
**Source:** `source.json`  
**Specification:** `https://raw.githubusercontent.com/altstoreio/FAQ/main/developers/make-a-source.md`  
**Validated:** 2026-11-27

## Errors

None.

## Warnings

None.

## Applied rules

- `Source > name`, `apps`, and `news`: required fields are present with the documented types.
- `Source > headerURL`: omitted; the field's live-doc hint allows it to default to the source icon.
- `Source > iconURL`: omitted; the field's live-doc hint allows it to default to the first app's icon.
- `Apps > marketplaceID`: omitted because the live-doc hint states it is not required for non-notarized AltStore Classic apps.
- `Apps > bundleIdentifier`: matches the IPA and is unique within the source.
- `Apps > name`, `developerName`, `localizedDescription`, `iconURL`, `versions`, and `appPermissions`: required fields are present with the documented types.
- `Apps > category`: `games` is one of the live specification's allowed values.
- `App Versions`: required `version`, `buildVersion`, `date`, `downloadURL`, and `size` fields are present with the documented types; the date is ISO 8601 and the version list is newest-first. Versions 0.1.1 through 0.1.7 also provide their verified SHA-256 digests.
- `App Permissions > entitlements` and `privacy`: both required containers are present and match the IPA, which declares no additional entitlements or usage-description privacy keys.
- `IPA packaging`: Jaunt version 0.1.7 is a valid ZIP payload containing one arm64 app bundle; its ad-hoc code signature passes strict `codesign` verification and is ready for AltStore to replace.
- Cross-field checks: no duplicate bundle identifiers, invalid screenshot shapes, invalid featured-app references, unknown keys, or null values are present.

Status meanings: `0` = no errors; `1` = errors block deployment; `2` = the rule pack could not be produced.
