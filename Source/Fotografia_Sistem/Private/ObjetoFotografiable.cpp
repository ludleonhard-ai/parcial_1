#include "ObjetoFotografiable.h"
#include "public/ObjetoFotografiable.h"
#include "Components/StaticMeshComponent.h"


AObjetoFotografiable::AObjetoFotografiable()
{
	PrimaryActorTick.bCanEverTick = false;
	
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	RootComponent = Mesh;
}

bool AObjetoFotografiable::CanBeFotografiable() const
{
	return !bWasFotografiable;
}

void AObjetoFotografiable::OnFotografiable()
{
	if (!CanBeFotografiable())
	{
		return;
	}
	
	bWasFotografiable = true;
	OnFotografiableVisual();
}
FFotografiableData AObjetoFotografiable::GetFotografiableData() const
{
	return FotografiableData;
}

