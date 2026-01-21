#include "MyPawn.h"
#include "MyPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/SpringArmComponent.h"

AMyPawn::AMyPawn()
{
	PrimaryActorTick.bCanEverTick = true;

	CapsuleComp = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CapsuleComp"));
	RootComponent = CapsuleComp;
	CapsuleComp->SetSimulatePhysics(false);

	SkeletalMeshComp = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeletalMeshComp"));
	SkeletalMeshComp->SetupAttachment(RootComponent);
	CapsuleComp->SetSimulatePhysics(false);

	SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComp"));
	SpringArmComp->SetupAttachment(RootComponent);
	SpringArmComp->bUsePawnControlRotation = false;
	SpringArmComp->TargetArmLength = 300.0f;

	CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	CameraComp->SetupAttachment(SpringArmComp, USpringArmComponent::SocketName);
	CameraComp->bUsePawnControlRotation = false;

	MoveSpeed = 1000.f;
	SpinSpeed = 40.0f;
}

void AMyPawn::BeginPlay()
{
	Super::BeginPlay();
}

void AMyPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AMyPawn::Move(const FInputActionValue& Value)
{
	const FVector MoveInput = Value.Get<FVector>();

	FVector DeltaLocation = FVector(MoveInput.Y, MoveInput.X, MoveInput.Z) * GetWorld()->GetDeltaSeconds();

	AddActorLocalOffset(DeltaLocation * MoveSpeed);
}

void AMyPawn::Look(const FInputActionValue& Value)
{
	const FVector LookInput = Value.Get<FVector>();

	FRotator CrrnetRotation = GetActorRotation();

	FRotator DeltaRotation = FRotator(LookInput.Y, LookInput.X, LookInput.Z) * GetWorld()->GetDeltaSeconds();

	AddActorLocalRotation(DeltaRotation * SpinSpeed);
}

void AMyPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (AMyPlayerController* PawnController = Cast<AMyPlayerController>(GetController()))
		{
			EnhancedInput->BindAction
			(
				PawnController->MoveAction,
				ETriggerEvent::Triggered,
				this,
				&AMyPawn::Move
			);

			EnhancedInput->BindAction
			(
				PawnController->LookAction,
				ETriggerEvent::Triggered,
				this,
				&AMyPawn::Look
			);
		}
	}
}