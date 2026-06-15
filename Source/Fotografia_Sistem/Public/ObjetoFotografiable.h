#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FotografiaInterface.h"
#include "ObjetoFotografiable.generated.h"
 
 
 class UStaticMeshComponent;
 
 UCLASS()
 class FOTOGRAFIA_SISTEM_API AObjetoFotografiable : public AActor, public IFotografiaInterface
 {
 GENERATED_BODY()
 	public:
 	AObjetoFotografiable();
 	virtual bool CanBeFotografiable() const override;
 	virtual void OnFotografiable() override;
 	virtual FFotografiableData GetFotografiableData() const override;
 	
 	protected:
 	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Fotografiable")
 	UStaticMeshComponent* Mesh;
 	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fotografiable")
 	FFotografiableData FotografiableData;
 	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Fotografiable")
 	bool bWasFotografiable = false;
 	UFUNCTION(BlueprintImplementableEvent, Category = "Fotografiable")
 	void OnFotografiableVisual();
 	
 
 	
 	
 };