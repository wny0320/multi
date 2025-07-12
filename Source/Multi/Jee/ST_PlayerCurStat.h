#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "ST_PlayerStat.h"
#include "ST_PlayerCurStat.generated.h"

USTRUCT(BlueprintType)
struct FST_PlayerCurStat : public FTableRowBase
{
	GENERATED_BODY()

public:
	UPROPERTY()
	FST_PlayerStat Stat;

	UPROPERTY(EditAnywhere, Category = "CurStat", BlueprintReadWrite)
	float CurHP = 100.0f;
	UPROPERTY(EditAnywhere, Category = "CurStat", BlueprintReadWrite)
	float CurStamina = 30.0f;
	UPROPERTY(EditAnywhere, Category = "CurStat", BlueprintReadWrite)
	int CurJumpCount = 0;
	UPROPERTY(EditAnywhere, Category = "CurStat", BlueprintReadWrite)
	float CurCatchRange = 500.0f;

	FST_PlayerCurStat()
	{
		CurHP = Stat.HP;
		CurStamina = Stat.Stamina;
		CurCatchRange = Stat.CatchRange;
	}
};