// Fill out your copyright notice in the Description page of Project Settings.


#include "PortaAtor.h"

// Sets default values
APortaAtor::APortaAtor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	DoorFrame = CreateDefaultSubobject<UStaticMeshComponent>("Door Frame");
	DoorFrame->SetupAttachment(RootComponent);

	Hinge = CreateDefaultSubobject<USceneComponent>("Hinge");
	Hinge->SetupAttachment(DoorFrame);

	Door = CreateDefaultSubobject<UStaticMeshComponent>("Door");
	Door->SetupAttachment(Hinge);
}

// Called when the game starts or when spawned
void APortaAtor::BeginPlay()
{
	Super::BeginPlay();
	
	if(CurveFloat){
		FOnTimelineFloat TimelineCallback;
		TimelineCallback.BindDynamic(this, &APortaAtor::OpenDoor);
		Timeline.AddInterpFloat(CurveFloat, TimelineCallback);
	}
}

// Called every frame
void APortaAtor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	Timeline.TickTimeline(DeltaTime);
}

void APortaAtor::OnInteract()
{
	UE_LOG(LogTemp, Warning, TEXT("Interagiu com a porta!"));
	if(bIsDoorClosed) {
		Timeline.Play();
	}
	else {
		Timeline.Reverse();
	}

	bIsDoorClosed = !bIsDoorClosed;
}

void APortaAtor::OpenDoor(float Value)
{
	FRotator DoorRotation = FRotator(0.f, Value * DoorRotationAngle, 0.f);
	Hinge->SetRelativeRotation(DoorRotation);
}
