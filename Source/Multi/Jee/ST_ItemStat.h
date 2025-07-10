#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "ST_ItemStat.generated.h"


USTRUCT(BlueprintType)
struct FST_ItemStat : public FTableRowBase
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stat")
    FString ItemName;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stat")
    float Price = 1000.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stat")
    float Weight = 5.0f;
};