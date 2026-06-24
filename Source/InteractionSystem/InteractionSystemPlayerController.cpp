// Copyright Epic Games, Inc. All Rights Reserved.


#include "InteractionSystemPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "InputMappingContext.h"
#include "InteractionSystemCameraManager.h"
#include "Blueprint/UserWidget.h"
#include "InteractionSystem.h"
#include "UI/InteractionWidget.h"
#include "Widgets/Input/SVirtualJoystick.h"

AInteractionSystemPlayerController::AInteractionSystemPlayerController()
{
	// set the player camera manager class
	PlayerCameraManagerClass = AInteractionSystemCameraManager::StaticClass();
}

void AInteractionSystemPlayerController::BeginPlay()
{
	Super::BeginPlay();

	
	// only spawn touch controls on local player controllers
	if (ShouldUseTouchControls() && IsLocalPlayerController())
	{
		// spawn the mobile controls widget
		MobileControlsWidget = CreateWidget<UUserWidget>(this, MobileControlsWidgetClass);

		if (MobileControlsWidget)
		{
			// add the controls to the player screen
			MobileControlsWidget->AddToPlayerScreen(0);

		} else {

			UE_LOG(LogInteractionSystem, Error, TEXT("Could not spawn mobile controls widget."));

		}

	}
	
	if (InteractionWidgetClass)
	{
		InteractionWidget = CreateWidget<UUserWidget>(this, InteractionWidgetClass);
		if (InteractionWidget)
		{
			InteractionWidget->AddToViewport();
			InteractionWidget->SetVisibility(ESlateVisibility::Hidden);
		}
	}
}

void AInteractionSystemPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	// only add IMCs for local player controllers
	if (IsLocalPlayerController())
	{
		// Add Input Mapping Context
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			for (UInputMappingContext* CurrentContext : DefaultMappingContexts)
			{
				Subsystem->AddMappingContext(CurrentContext, 0);
			}

			// only add these IMCs if we're not using mobile touch input
			if (!ShouldUseTouchControls())
			{
				for (UInputMappingContext* CurrentContext : MobileExcludedMappingContexts)
				{
					Subsystem->AddMappingContext(CurrentContext, 0);
				}
			}
		}
	}
	
}

bool AInteractionSystemPlayerController::ShouldUseTouchControls() const
{
	// are we on a mobile platform? Should we force touch?
	return SVirtualJoystick::ShouldDisplayTouchInterface() || bForceTouchControls;
}

void AInteractionSystemPlayerController::ShowInteractWidget(const FText& InteractionText)
{
	if (!InteractionWidget)
	{
		return;
	}
	
	UInteractionWidget* CastedWidget = Cast<UInteractionWidget>(InteractionWidget);
	CastedWidget->SetInteractionText(InteractionText);
	InteractionWidget->SetVisibility(ESlateVisibility::Visible);
	UE_LOG(LogTemp, Warning, TEXT("Show Interact Widget"))
}

void AInteractionSystemPlayerController::HiddenInteractWidget()
{
	if (!InteractionWidget)
	{
		return;
	}
	InteractionWidget->SetVisibility(ESlateVisibility::Hidden);
	UE_LOG(LogTemp, Warning, TEXT("Hidden Interact Widget"))
}

