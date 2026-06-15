#pragma once
#include "CoreMinimal.h"
#include "FotografiableData.generated.h"
USTRUCT(BlueprintType)
struct FOTOGRAFIA_SISTEM_API FFotografiableData
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fotografia")
	FName Id;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fotografia")
	FText DisplayName;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fotografia", meta = (MultiLine = "true"))
	FText Description;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fotografia")
	int32 EvidenceValue = 1;
};

USTRUCT(BlueprintType)
struct  FOTOGRAFIA_SISTEM_API FFotografiaTomada 
{
	GENERATED_BODY()
	UPROPERTY(BlueprintReadOnly, Category = "Fotografia tomada")
	FName Id;
	UPROPERTY(BlueprintReadOnly, Category = "Fotografia tomada")
	FText DisplayName;
	UPROPERTY(BlueprintReadOnly, Category = "Fotografia tomada")
	FText Description;
	UPROPERTY(BlueprintReadOnly, Category = "Fotografia tomada")
	int32 EvidenceValue = 1;
	
};