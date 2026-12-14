#include "ValidationExample.h"
#include "Misc/DataValidation.h"

#define LOCTEXT_NAMESPACE "ValidationExample"

EDataValidationResult UValidationExampleItem::IsDataValid(FDataValidationContext& Context) const
{
    const EDataValidationResult Parent = Super::IsDataValid(Context);
    if (ItemId.IsNone())
    {
        Context.AddError(FText::Format(LOCTEXT("MissingId", "{0} has no ItemId. Assign an ID before adding it to a catalog."),
            FText::FromString(GetPathName())));
        return EDataValidationResult::Invalid;
    }
    return Parent == EDataValidationResult::Invalid ? Parent : EDataValidationResult::Valid;
}

bool UValidationExampleCatalogValidator::CanValidateAsset_Implementation(
    const FAssetData&, UObject* Object, FDataValidationContext&) const
{
    return Object && Object->IsA<UValidationExampleCatalog>();
}

EDataValidationResult UValidationExampleCatalogValidator::ValidateLoadedAsset_Implementation(
    const FAssetData&, UObject* Object, FDataValidationContext&)
{
    const auto* Catalog = CastChecked<UValidationExampleCatalog>(Object);
    TMap<FName, int32> FirstIndex;
    bool bFailed = false;
    for (int32 Index = 0; Index < Catalog->Items.Num(); ++Index)
    {
        const UValidationExampleItem* Item = Catalog->Items[Index];
        if (!Item || Item->ItemId.IsNone())
        {
            AssetFails(Object, FText::Format(LOCTEXT("BadEntry", "{0} Items[{1}] needs an item with a non-empty ItemId."),
                FText::FromString(Catalog->GetPathName()), Index));
            bFailed = true;
            continue;
        }
        if (const int32* First = FirstIndex.Find(Item->ItemId))
        {
            AssetFails(Object, FText::Format(LOCTEXT("DuplicateId",
                "{0} Items[{1}] and Items[{2}] share ID {3}. Remove the duplicate or assign distinct IDs."),
                FText::FromString(Catalog->GetPathName()), *First, Index, FText::FromName(Item->ItemId)));
            bFailed = true;
            continue;
        }
        FirstIndex.Add(Item->ItemId, Index);
    }
    if (bFailed)
    {
        return EDataValidationResult::Invalid;
    }
    AssetPasses(Object);
    return EDataValidationResult::Valid;
}
#undef LOCTEXT_NAMESPACE
