#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "HumanCentipedeCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UNiagaraComponent;
class UInputAction;
class AHumanCentipedeTrail;
class UAnimMontage;
class UHumanCentipedeInventoryComponent;
class USphereComponent;
class AHumanCentipedePowerUp_EMP;
struct FInputActionValue;
enum class EPlayerColorType : uint8;

UCLASS(abstract)
class HUMANCENTIPEDE_API AHumanCentipedeCharacter : public ACharacter
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UCameraComponent> FollowCamera;

public:
	AHumanCentipedeCharacter();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USphereComponent> MagnetSphere;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UHumanCentipedeInventoryComponent> InventoryComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> EMPWeaponMesh;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Combat")
	bool bIsAimingEMP;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Combat")
	TObjectPtr<AHumanCentipedePowerUp_EMP> EquippedEMPItem;

	UPROPERTY(EditDefaultsOnly, Category = "Camera")
	float AimTargetArmLength;

	UPROPERTY(EditDefaultsOnly, Category = "Camera")
	FVector AimSocketOffset;

	void EquipEMPWeapon(AHumanCentipedePowerUp_EMP* EMPItem);

	UFUNCTION(NetMulticast, Reliable)
	void MulticastToggleEMPWeapon(bool bShow);

	void StartAiming();
	void StopAiming();

	UFUNCTION(Server, Reliable)
	void ServerSetAiming(bool bIsAiming);

	void ShootEMP();

	UFUNCTION(Server, Reliable)
	void ServerShootEMP();

	UFUNCTION(NetMulticast, Reliable)
	void MulticastPlayShootAnim();

	void SeverTrail(AHumanCentipedeTrail* HitSegment);

	UFUNCTION(BlueprintCallable, Category = "Input")
	virtual void DoMove(float Right, float Forward);

	UFUNCTION(BlueprintCallable, Category = "Input")
	virtual void DoLook(float Yaw, float Pitch);

	UFUNCTION(BlueprintCallable, Category = "Input")
	virtual void DoJumpStart();

	UFUNCTION(BlueprintCallable, Category = "Input")
	virtual void DoJumpEnd();

	UFUNCTION(BlueprintCallable, Category = "Input")
	virtual void DoRoll();

	UFUNCTION(Server, Reliable)
	void ServerDoRoll();

	UFUNCTION(NetMulticast, Reliable)
	void MulticastDoRoll();

	void EndRoll();
	void UseItem1();
	void UseItem2();

	UFUNCTION(Server, Reliable)
	void ServerUseItem(int32 SlotIndex);

	FORCEINLINE USpringArmComponent* GetCameraBoom() const { return CameraBoom; }
	FORCEINLINE UCameraComponent* GetFollowCamera() const { return FollowCamera; }

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void Destroyed() override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	void UpdateTrailLogic();
	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);

	FTimerHandle TrailLogicTimerHandle;

	UPROPERTY(EditDefaultsOnly, Category = "Spawning")
	TSubclassOf<AHumanCentipedeTrail> TrailClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UNiagaraComponent> TrailNiagaraComp;

	UPROPERTY(EditDefaultsOnly, Category = "Trail Settings")
	float SegmentSpacing;

	UPROPERTY(EditDefaultsOnly, Category = "Trail Settings")
	float TrailZOffset;

	FVector LastSegmentLocation;

	UPROPERTY()
	TArray<TObjectPtr<AHumanCentipedeTrail>> ActiveSegments;

	EPlayerColorType LastAppliedColorType;
	float LastAppliedLength;

	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> RollMontage;

	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> ShootMontage;

	float DefaultCapsuleHalfHeight;
	FVector DefaultMeshRelativeLocation;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> JumpAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> MouseLookAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> RollAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> UseItem1Action;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> UseItem2Action;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> ShootAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> AimAction;

	float ZeroSpeedDuration;
};