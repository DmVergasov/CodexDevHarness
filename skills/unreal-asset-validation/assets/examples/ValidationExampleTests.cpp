#include "ValidationExample.h"

#if WITH_DEV_AUTOMATION_TESTS
#include "Editor.h"
#include "EditorValidatorSubsystem.h"
#include "Misc/AutomationTest.h"
#include "Misc/DataValidation.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FValidationExampleItemTest, "ValidationExample.Item",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FValidationExampleItemTest::RunTest(const FString&)
{
    auto* Item = NewObject<UValidationExampleItem>();
    FDataValidationContext Missing;
    TestTrue(TEXT("Missing ID rejected"), Item->IsDataValid(Missing) == EDataValidationResult::Invalid);
    TestEqual(TEXT("One actionable error"), Missing.GetNumErrors(), 1u);

    Item->ItemId = TEXT("Oak");
    FDataValidationContext Fixed;
    TestTrue(TEXT("Assigned ID accepted"), Item->IsDataValid(Fixed) == EDataValidationResult::Valid);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FValidationExampleCatalogTest, "ValidationExample.Catalog",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FValidationExampleCatalogTest::RunTest(const FString&)
{
    auto* Subsystem = GEditor->GetEditorSubsystem<UEditorValidatorSubsystem>();
    UTEST_NOT_NULL(TEXT("Data Validation enabled"), Subsystem);
    auto* Catalog = NewObject<UValidationExampleCatalog>();
    auto* A = NewObject<UValidationExampleItem>();
    auto* B = NewObject<UValidationExampleItem>();
    A->ItemId = B->ItemId = TEXT("Oak");
    Catalog->Items.Add(A);
    Catalog->Items.Add(B);

    FDataValidationContext Duplicate;
    TestTrue(TEXT("Registered validator rejects duplicate IDs"),
        Subsystem->IsObjectValidWithContext(Catalog, Duplicate) == EDataValidationResult::Invalid);
    TestEqual(TEXT("One duplicate"), Duplicate.GetNumErrors(), 1u);

    B->ItemId = TEXT("Ash");
    FDataValidationContext Fixed;
    TestTrue(TEXT("Distinct IDs accepted"),
        Subsystem->IsObjectValidWithContext(Catalog, Fixed) == EDataValidationResult::Valid);

    Catalog->Items.Add(nullptr);
    FDataValidationContext Empty;
    TestTrue(TEXT("Missing reference rejected"),
        Subsystem->IsObjectValidWithContext(Catalog, Empty) == EDataValidationResult::Invalid);
    return true;
}
#endif
