# Coverage and rollout

Read the project's validator subsystem, settings, module loading phases and CI entry point. Check which use cases are enabled and whether warnings or an Invalid result from the asset suppress other checks. Verify the validator is discovered after a fresh editor launch.

## Example proposal

A catalog resolves items by ID. If a missing or duplicate ID silently selects the wrong entry, propose a required item ID on the item and unique IDs within each catalog. Confirm whether duplicates are intentionally allowed. Ask which of these checks to include unless already requested.

| Trigger | What the example checks | Gap to verify in the host |
| --- | --- | --- |
| Save | Saved item ID or entries of the saved catalog | Editing only an item need not revalidate catalogs referencing it |
| Manual | Selected items and catalogs with their entries | Selection may exclude other affected catalogs |
| Commandlet | Catalogs and items included in the actual batch | Changed-file jobs may need reverse dependencies or a full scan |

## Maps and external actors

- On save, use the saved asset and associated external objects from the validation context. Compare with other actors as needed, but report only violations attributable to saved objects. Avoid resurfacing unrelated legacy errors on each save.
- For a closed partitioned map, test with unloaded cells. Inspect registry tags and actor descriptors for the selected engine. Do not assume a loaded actor class, a populated external-object context or full coverage from iterating live actors.
- For simple identifiers consider descriptor metadata such as GetActorDescProperties. Warn about missing metadata in old packages. For complex data choose an explicit loading strategy or document partial coverage. Avoid silently mass-resaving packages.
- Test a changed external actor, an unchanged neighbor and a closed map. Inspect whether the batch includes owners of changed or deleted packages and instances affected by Blueprint defaults.

## Verification

Prefer the project's validator runner and narrow input lists. Test a known offender and a corrected asset in a disposable host. Confirm messages, exit status and the selected asset count. A successful process with zero relevant assets proves nothing. For existing content record the scan scope, violation count and remaining blind spots before switching on blocking enforcement.

## Example host

The three files in assets/examples were built in a UE 5.8.3 Editor module with Default loading phase and the DataValidation plugin enabled. Place them together in the disposable module's Private directory. The tested module used Core, CoreUObject, Engine, UnrealEd, DataValidation and AssetRegistry as private dependencies. Build the Editor target and run the ValidationExample automation group with isolated Saved storage.

The tests exercise transient objects and subsystem discovery. They do not save files, open the Validate Data UI or execute a validation commandlet. The sample catalog owns hard references for simplicity. Avoid loading a production asset graph on save. Keep runtime asset types in their existing module with editor-only overrides guarded, and keep editor validator dependencies out of runtime builds.
