#include "WeaponBase.h"
#include "CS3Projectile.h"
#include "Kismet/GameplayStatics.h"
#include "../Characters/CS3Character.h"
#include "GameFramework/PlayerController.h"
#include "Camera/CameraComponent.h"
#include "Engine/Engine.h"

// Sets default values
AWeaponBase::AWeaponBase()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	MagazineCapacity = 30;
	ReserveAmmoCapacity = 90;
}

// Called when the game starts or when spawned
void AWeaponBase::BeginPlay()
{
	Super::BeginPlay();

	CurrentAmmoInMagazine = MagazineCapacity;
	CurrentReserveAmmo = ReserveAmmoCapacity;
}

// Called every frame
void AWeaponBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 0.f, FColor::Yellow, FString::Printf(TEXT("Ammo: %d / %d"), CurrentAmmoInMagazine, CurrentReserveAmmo));
	}
}

void AWeaponBase::Fire()
{
	if (CurrentAmmoInMagazine > 0)
	{
		CurrentAmmoInMagazine--;

		if (FireSound)
		{
			UGameplayStatics::PlaySoundAtLocation(this, FireSound, GetActorLocation());
		}

		if (ProjectileClass)
		{
			UWorld* const World = GetWorld();
			if (World)
			{
				ACS3Character* OwnerCharacter = Cast<ACS3Character>(GetOwner());
				if (OwnerCharacter)
				{
					APlayerController* PlayerController = Cast<APlayerController>(OwnerCharacter->GetController());
					if (PlayerController)
					{
						const FRotator SpawnRotation = PlayerController->GetControlRotation();
						const FVector SpawnLocation = OwnerCharacter->GetFirstPersonCameraComponent()->GetComponentLocation() + SpawnRotation.Vector() * 100.f;

						FActorSpawnParameters ActorSpawnParams;
						ActorSpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButDontSpawnIfColliding;
						ActorSpawnParams.Owner = this;
						ActorSpawnParams.Instigator = OwnerCharacter;

						World->SpawnActor<ACS3Projectile>(ProjectileClass, SpawnLocation, SpawnRotation, ActorSpawnParams);
					}
				}
			}
		}
	}
	else
	{
		if (EmptyMagazineSound)
		{
			UGameplayStatics::PlaySoundAtLocation(this, EmptyMagazineSound, GetActorLocation());
		}
	}
}

void AWeaponBase::Reload()
{
	if (CurrentReserveAmmo > 0 && CurrentAmmoInMagazine < MagazineCapacity)
	{
		if (ReloadSound)
		{
			UGameplayStatics::PlaySoundAtLocation(this, ReloadSound, GetActorLocation());
		}
		
		const int32 AmmoToReload = MagazineCapacity - CurrentAmmoInMagazine;
		const int32 AmmoFromReserve = FMath::Min(AmmoToReload, CurrentReserveAmmo);

		CurrentAmmoInMagazine += AmmoFromReserve;
		CurrentReserveAmmo -= AmmoFromReserve;
	}
}
