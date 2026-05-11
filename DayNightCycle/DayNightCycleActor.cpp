// Fill out your copyright notice in the Description page of Project Settings.


#include "DayNightCycleActor.h"

// Sets default values
ADayNightCycleActor::ADayNightCycleActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ADayNightCycleActor::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ADayNightCycleActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

    if (DayDurationMinutes <= 0.0f) return;

    // Calculate time advance: 24 hours / (minutes * 60 seconds) * DeltaTime
    float TimeAdvance = (24.0f / (DayDurationMinutes * 60.0f)) * DeltaTime;
    TimeOfDay += TimeAdvance;

    // Wrap around after 24 hours
    if (TimeOfDay >= 24.0f)
    {
        TimeOfDay -= 24.0f;
    }

    UpdateSunPositionFromTime();
}

void ADayNightCycleActor::UpdateSunPositionFromTime()
{
    if (SunLight)
    {
        // Convert TimeOfDay (0-24) to rotation (0-360 degrees)
        float SunAngle = (TimeOfDay / 24.0f) * 360.0f;
        FRotator NewRotation = FRotator(SunAngle + 90.0f, 0.0f, 0.0f);

        SunLight->SetActorRotation(NewRotation);
    }
}

