// Fill out your copyright notice in the Description page of Project Settings.


#include "EX2C/MinhaPersonagem.h"
#include "InputMappingContext.h"
#include "PortaAtor.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

// Sets default values
AMinhaPersonagem::AMinhaPersonagem()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	SpringArm = CreateDefaultSubobject<USpringArmComponent>("Spring Arm");
	SpringArm->SetupAttachment(RootComponent);
	SpringArm->bUsePawnControlRotation = true;

	Camera = CreateDefaultSubobject<UCameraComponent>("Camera");
	Camera->SetupAttachment(SpringArm);

	bUseControllerRotationYaw = false;
	GetCharacterMovement()->bOrientRotationToMovement = false;
}

// Called when the game starts or when spawned
void AMinhaPersonagem::BeginPlay()
{
	Super::BeginPlay();
	
}



// Called every frame
void AMinhaPersonagem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AMinhaPersonagem::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	if (APlayerController* PlayerController = Cast<APlayerController>(GetController())) {
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer())) 
		{
			Subsystem->AddMappingContext(InputMapping, 0);
		}
	}
	if(UEnhancedInputComponent* Input = CastChecked<UEnhancedInputComponent>(PlayerInputComponent)) {
		Input->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AMinhaPersonagem::Move);
		Input->BindAction(LookAction, ETriggerEvent::Triggered, this, &AMinhaPersonagem::Look);
		Input->BindAction(JumpAction, ETriggerEvent::Triggered, this, &AMinhaPersonagem::Jump);
		Input->BindAction(Interactaction, ETriggerEvent::Triggered, this, &AMinhaPersonagem::Interact);

	}
}

void AMinhaPersonagem::Move(const FInputActionValue& InputValue)
{
	FVector2D InputVector = InputValue.Get<FVector2D>();
	if(IsValid(GetController())) {
		FRotator Rotation = GetController()->GetControlRotation();
		FRotator YawRotation(0, Rotation.Yaw, 0);
		FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
		AddMovementInput(ForwardDirection, InputVector.Y);
		AddMovementInput(RightDirection, InputVector.X);
	}
}

void AMinhaPersonagem::Look(const FInputActionValue& InputValue)
{
	FVector2D InputVector = InputValue.Get<FVector2D>();

	if (IsValid(GetController())) {
		AddControllerPitchInput(InputVector.Y);
		AddControllerYawInput(InputVector.X);
	}
}
void AMinhaPersonagem::Jump()
{
	ACharacter::Jump();
}

void AMinhaPersonagem::Interact()
{
	if (Camera == nullptr) return;

	FHitResult HitResult;
	FVector Start = Camera->GetComponentLocation();
	FVector End = Start + Camera->GetForwardVector() * 350.f;
	GetWorld()->LineTraceSingleByChannel(HitResult, Start, End, ECollisionChannel::ECC_Visibility);

	APortaAtor* Door = Cast<APortaAtor>(HitResult.GetActor());
	if(Door) {
		Door->OnInteract();
	}
}
