#include "ComponenteFotografia.h"

#include "DrawDebugHelpers.h"
#include "Engine/Engine.h"
#include "FotografiaInterface.h"
#include "GameFramework/Controller.h"
#include "GameFramework/Pawn.h"

UComponenteFotografia::UComponenteFotografia()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UComponenteFotografia::BeginPlay()
{
	Super::BeginPlay();
}

void UComponenteFotografia::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	ActualizarDeteccion();
}

void UComponenteFotografia::SacarFoto()
{
	AActor* ActorEncontrado = BuscarActorFotografiable();

	if (!ActorEncontrado || !ActorEncontrado->GetClass()->ImplementsInterface(UFotografiaInterface::StaticClass()))
	{
		OnFotoFallida.Broadcast();

		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 1.5f, FColor::Red, TEXT("No hay evidencia fotografiable"));
		}

		return;
	}

	IFotografiaInterface* Fotografiable = Cast<IFotografiaInterface>(ActorEncontrado);
	if (!Fotografiable || !Fotografiable->CanBeFotografiable())
	{
		OnFotoFallida.Broadcast();

		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 1.5f, FColor::Red, TEXT("Evidencia ya registrada"));
		}

		return;
	}

	const FFotografiableData Datos = Fotografiable->GetFotografiableData();

	Fotografiable->OnFotografiable();
	RegistrarFoto(Datos);
	OnFotoTomada.Broadcast(ActorEncontrado, Datos);

	if (GEngine)
	{
		const FString Mensaje = FString::Printf(
			TEXT("Evidencia fotografiada: %s | Descripcion: %s | Valor: %d"),
			*Datos.DisplayName.ToString(),
			*Datos.Description.ToString(),
			Datos.EvidenceValue
		);

		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, Mensaje);
	}
}

TArray<FFotografiaTomada> UComponenteFotografia::GetFotosTomadas() const
{
	return FotosTomadas;
}

AActor* UComponenteFotografia::BuscarActorFotografiable() const
{
	AActor* Owner = GetOwner();

	if (!Owner || !GetWorld())
	{
		return nullptr;
	}

	FVector ViewLocation;
	FRotator ViewRotation;

	if (APawn* PawnOwner = Cast<APawn>(Owner))
	{
		if (AController* Controller = PawnOwner->GetController())
		{
			Controller->GetPlayerViewPoint(ViewLocation, ViewRotation);
		}
		else
		{
			ViewLocation = Owner->GetActorLocation();
			ViewRotation = Owner->GetActorRotation();
		}
	}
	else
	{
		ViewLocation = Owner->GetActorLocation();
		ViewRotation = Owner->GetActorRotation();
	}

	const FVector TraceStart = ViewLocation;
	const FVector TraceEnd = TraceStart + ViewRotation.Vector() * DistanciaTrace;

	FHitResult HitResult;

	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(Owner);

	const bool bHit = GetWorld()->LineTraceSingleByChannel(
		HitResult,
		TraceStart,
		TraceEnd,
		CanalTrace,
		QueryParams
	);

	if (bMostrarDebugTrace)
	{
		DrawDebugLine(
			GetWorld(),
			TraceStart,
			TraceEnd,
			bHit ? FColor::Green : FColor::Red,
			false,
			0.05f,
			0,
			2.0f
		);
	}

	if (!bHit)
	{
		return nullptr;
	}

	AActor* HitActor = HitResult.GetActor();

	if (HitActor && HitActor->GetClass()->ImplementsInterface(UFotografiaInterface::StaticClass()))
	{
		return HitActor;
	}

	return nullptr;
}

void UComponenteFotografia::ActualizarDeteccion()
{
	AActor* ActorDetectado = BuscarActorFotografiable();

	if (ActorDetectado != UltimoActorDetectado)
	{
		UltimoActorDetectado = ActorDetectado;

		if (ActorDetectado)
		{
			OnObjetivoFotografiableDetectado.Broadcast(ActorDetectado);
		}
	}
}

void UComponenteFotografia::RegistrarFoto(const FFotografiableData& Datos)
{
	if (YaEstaRegistrado(Datos.Id))
	{
		return;
	}

	FFotografiaTomada NuevaFoto;
	NuevaFoto.Id = Datos.Id;
	NuevaFoto.DisplayName = Datos.DisplayName;
	NuevaFoto.Description = Datos.Description;
	NuevaFoto.EvidenceValue = Datos.EvidenceValue;

	FotosTomadas.Add(NuevaFoto);
}

bool UComponenteFotografia::YaEstaRegistrado(FName Id) const
{
	for (const FFotografiaTomada& Foto : FotosTomadas)
	{
		if (Foto.Id == Id)
		{
			return true;
		}
	}

	return false;
}