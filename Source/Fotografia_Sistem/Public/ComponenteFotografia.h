#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "FotografiableData.h"
#include "ComponenteFotografia.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnObjetivoFotografiableDetectado, AActor*, ActorDetectado);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnFotoFallida);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnFotoTomada, AActor*, ActorFotografiado, FFotografiableData, DatosFotografiables);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class FOTOGRAFIA_SISTEM_API UComponenteFotografia : public UActorComponent
{
	GENERATED_BODY()
	public:
	UComponenteFotografia();
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	UFUNCTION(BlueprintCallable, Category = "Fotografia")
	void SacarFoto();
	UFUNCTION(BlueprintCallable, Category = "Fotografia")
	TArray<FFotografiaTomada> GetFotosTomadas() const;
	UPROPERTY(BlueprintAssignable, Category = "Fotografia")
	FOnObjetivoFotografiableDetectado OnObjetivoFotografiableDetectado;
	UPROPERTY(BlueprintAssignable, Category = "Fotografia")
	FOnFotoFallida OnFotoFallida;
	UPROPERTY(BlueprintAssignable, Category = "Fotografia")
	FOnFotoTomada OnFotoTomada;
	
	protected:
	  virtual void BeginPlay() override;
	
   private:
	UPROPERTY(EditAnywhere, Category = "Fotografia")
	float DistanciaTrace = 1000.0f;
	UPROPERTY(EditAnywhere, Category = "Fotografia")
	TEnumAsByte<ECollisionChannel> CanalTrace = ECC_Visibility;
	UPROPERTY(EditAnywhere, Category = "Fotografia")
	bool bMostrarDebugTrace = true;
	UPROPERTY()
	AActor* UltimoActorDetectado = nullptr;
	UPROPERTY()
	TArray<FFotografiaTomada> FotosTomadas;
	AActor* BuscarActorFotografiable() const;
	void ActualizarDeteccion();
	void RegistrarFoto(const FFotografiableData& Datos);
	bool YaEstaRegistrado(FName Id) const;
	
	
	
	
};
