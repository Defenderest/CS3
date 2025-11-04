// Copyright Epic Games, Inc. All Rights Reserved.

#include "TP_PickUpComponent.h"
#include "../Weapon/WeaponBase.h"

UTP_PickUpComponent::UTP_PickUpComponent()
{
	// Setup the Sphere Collision
	SphereRadius = 32.f;
}

void UTP_PickUpComponent::BeginPlay()
{
	Super::BeginPlay();

	// Register our Overlap Event
	OnComponentBeginOverlap.AddDynamic(this, &UTP_PickUpComponent::OnSphereBeginOverlap);
}

void UTP_PickUpComponent::OnSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// Checking if it is a First Person Character overlapping
	ACS3Character* Character = Cast<ACS3Character>(OtherActor);
	if(Character != nullptr)
	{
		// Unregister from the Overlap Event so it is no longer triggered
		OnComponentBeginOverlap.RemoveAll(this);

		AWeaponBase* Weapon = Cast<AWeaponBase>(GetOwner());
		if (Weapon)
		{
			Character->EquipWeapon(Weapon);
			SetCollisionEnabled(ECollisionEnabled::NoCollision);
		}

		// Notify that the actor is being picked up
		OnPickUp.Broadcast(Character);
	}
}
