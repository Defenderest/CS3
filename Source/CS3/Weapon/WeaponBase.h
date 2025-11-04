#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WeaponBase.generated.h"

UCLASS()
class CS3_API AWeaponBase : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWeaponBase();

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Ammo")
	int32 MagazineCapacity;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Ammo")
	int32 ReserveAmmoCapacity;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Ammo")
	int32 CurrentAmmoInMagazine;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Ammo")
	int32 CurrentReserveAmmo;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	TSubclassOf<class ACS3Projectile> ProjectileClass;
	
	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	class USoundBase* FireSound;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	class USoundBase* ReloadSound;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	class USoundBase* EmptyMagazineSound;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	class UAnimMontage* FireAnimMontage;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	class UAnimMontage* ReloadAnimMontage;

	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void Fire();
	void Reload();

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	class UAnimMontage* GetFireAnimMontage() const { return FireAnimMontage; }

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	class UAnimMontage* GetReloadAnimMontage() const { return ReloadAnimMontage; }
};
