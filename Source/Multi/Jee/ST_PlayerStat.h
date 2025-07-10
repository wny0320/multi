#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "ST_PlayerStat.generated.h"

USTRUCT(BlueprintType)
struct FST_PlayerStat : public FTableRowBase
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stat")
    float HP = 100.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stat")
    float Stamina = 30.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stat")
    int JumpCount = 2;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stat")
    float Strength = 5.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stat")
    float Speed = 300.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stat")
    float CatchRange = 1500.0f;
};