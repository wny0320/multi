#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "ST_ItemCurStat.generated.h"

USTRUCT(BlueprintType)
struct FST_ItemCurStat : public FTableRowBase
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stat")
    float CurPrice = 1000.0f;
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stat")
    float CurWeight= 5.0f;

};