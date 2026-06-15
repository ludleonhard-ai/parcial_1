#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "FotografiableData.h"
#include "FotografiaInterface.generated.h"


UINTERFACE(Blueprintable)
class FOTOGRAFIA_SISTEM_API UFotografiaInterface : public UInterface
{
	GENERATED_BODY()
};

class FOTOGRAFIA_SISTEM_API IFotografiaInterface
{
	GENERATED_BODY()
	
	public:
	virtual bool CanBeFotografiable() const
	{
		return false;
	}
	virtual void OnFotografiable()
	{
		
	}
	virtual FFotografiableData GetFotografiableData() const
	{
		return FFotografiableData();
	}
	
};