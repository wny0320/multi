// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "WCharacter.h"
#include "WMainWidget.h"
#include "WGameInstance.h"
#include "../Kang/Widgets/ChatWidgetBase.h"
#include "WInterface.h"

#include "WPlayerController.generated.h"

/**
 *
 */
UCLASS()
class MULTI_API AWPlayerController : public APlayerController
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;

public:
	virtual void SetupInputComponent() override;

	/*--------------------------------------------------------------------------------
									Function Input Action
	--------------------------------------------------------------------------------*/
	UFUNCTION()
	void Move(const FInputActionValue& Value);

	UFUNCTION()
	void Jump(const FInputActionValue& Value);

	UFUNCTION()
	void RunPressed(const FInputActionValue& Value);

	UFUNCTION()
	void RunReleased(const FInputActionValue& Value);

	UFUNCTION()
	void Look(const FInputActionValue& Value);

	UFUNCTION()
	void OnCrouch(const FInputActionValue& Value);
	UFUNCTION()
	void OffCrouch(const FInputActionValue& Value);

	UFUNCTION()
	void Hide(const FInputActionValue& Value);

	UFUNCTION()
	void Map(const FInputActionValue& Value);

	UFUNCTION()
	void OnGrab(const FInputActionValue& Value);
	UFUNCTION()
	void OffGrab(const FInputActionValue& Value);

	UFUNCTION()
	void Extract(const FInputActionValue& Value);

	UFUNCTION()
	void ChangeView(const FInputActionValue& Value);
	
	UFUNCTION()
	void FlashLight(const FInputActionValue& Value);

	UFUNCTION()
	void SetDeathInputMode();

	UFUNCTION()
	void SetDefaultInputMode();

	void RequestPushCart(AActor* CartActor, const FVector& TargetLocation);

	UFUNCTION()
	void AdjustCatchRange(const FInputActionValue& Value);

	/*--------------------------------------------------------------------------------
									Network Input Action
	--------------------------------------------------------------------------------*/

	UFUNCTION(Server, Reliable)
	void ServerHandleOnCrouchInput();
	UFUNCTION(Server, Reliable)
	void ServerHandleOffCrouchInput();


	UFUNCTION(Server, Reliable)
	void ServerHandleOnGrabInput(bool SIsGrab);
	UFUNCTION(Server, Reliable)
	void ServerHandleOffGrabInput(bool SIsGrab);

	UFUNCTION(Server, Reliable)
	void Server_RequestPushCart(AActor* Cart, const FVector& TargetLocation);

	/*--------------------------------------------------------------------------------
									network for console widget
	--------------------------------------------------------------------------------*/
	UFUNCTION(Server, Reliable, WithValidation)
	void C2S_Request(const FText& Message);
	bool C2S_Request_Validate(class FText const&);
	void C2S_Request_Implementation(class FText const& Message);

	UFUNCTION(Client, Reliable)
	void S2C_Request(const FText& Message);
	void S2C_Request_Implementation(class FText const& Message);


	/*--------------------------------------------------------------------------------
									console widget for hud
	--------------------------------------------------------------------------------*/
	UPROPERTY(VisibleAnywhere, Category = "UI", BlueprintReadWrite)
	TObjectPtr<UChatWidgetBase> ChatWidgetObject;

	UFUNCTION(BlueprintImplementableEvent)
	void CloseConsoleWidget();
	/*--------------------------------------------------------------------------------
									Value Input Action
	--------------------------------------------------------------------------------*/
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Widget")
	TSubclassOf<UUserWidget> WidgetClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Widget")
	UUserWidget* WidgetInstance;

	UPROPERTY()
	class UWMainWidget* MainWidgetRef;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> IA_Move;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> IA_Jump;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> IA_Run;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> IA_Look;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> IA_Crouch;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> IA_Hide;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> IA_Map;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> IA_Grab;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> IA_Extract;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> IA_CatchRanget;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> IA_ChangeView;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> IA_Light;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputMappingContext> IMC_Default;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputMappingContext> IMC_Death;

	TArray<ACharacter*> AlivePlayers;
	int32 CurrentSpectateIndex = 0;

public:
	virtual void OnPossess(APawn* InPawn) override;
	virtual void OnRep_PlayerState() override;

	void SetupMainWidgetToPlayerState();

	void UpdateLevelMoneyUI();

	void UpdatePlayerMoneyUI();

	UFUNCTION(Client, Reliable)
	void Client_UpdateLevelMoneyUI();
};
