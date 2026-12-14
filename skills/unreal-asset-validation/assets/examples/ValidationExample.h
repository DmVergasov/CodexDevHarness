#pragma once

#include "CoreMinimal.h"
#include "EditorValidatorBase.h"
#include "Engine/DataAsset.h"
#include "ValidationExample.generated.h"

// Keep this entire example in an editor module. Real runtime items only need
// their IsDataValid override guarded by WITH_EDITOR in the runtime module.
UCLASS()
class UValidationExampleItem : public UDataAsset
{
    GENERATED_BODY()
public:
    UPROPERTY(EditAnywhere, Category="Item")
    FName ItemId;

    virtual EDataValidationResult IsDataValid(FDataValidationContext& Context) const override;
};

UCLASS()
class UValidationExampleCatalog : public UDataAsset
{
    GENERATED_BODY()
public:
    UPROPERTY(EditAnywhere, Category="Catalog")
    TArray<TObjectPtr<UValidationExampleItem>> Items;
};

UCLASS()
class UValidationExampleCatalogValidator : public UEditorValidatorBase
{
    GENERATED_BODY()
protected:
    virtual bool CanValidateAsset_Implementation(const FAssetData& Data, UObject* Object,
        FDataValidationContext& Context) const override;
    virtual EDataValidationResult ValidateLoadedAsset_Implementation(const FAssetData& Data,
        UObject* Object, FDataValidationContext& Context) override;
};
