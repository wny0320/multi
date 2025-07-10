#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "ST_ShopItem.generated.h"

USTRUCT(BlueprintType)
struct FShopItem : public FTableRowBase
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FName ID;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FString Name;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 Cost;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FString Description;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TSubclassOf<class AActor> ItemClass;
};

