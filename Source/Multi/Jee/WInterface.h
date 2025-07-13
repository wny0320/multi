#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "WInterface.generated.h"

class WGrabComponent;
class WPushableComponent;

UINTERFACE(BlueprintType)
class MULTI_API UWInterface : public UInterface
{
	GENERATED_BODY()
};

class MULTI_API IWInterface
{
	GENERATED_BODY()

public :
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "LeftMouse")
	void OnLeftMouseClick(AActor* ClickedBy);
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "LeftMouse")
	void OffLeftMouseClick(AActor* ClickedBy);

public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interaction")
	bool CanBeGrabbed() const;

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interaction")
	bool CanBePushed() const;
};

