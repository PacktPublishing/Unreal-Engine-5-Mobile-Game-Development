// Fill out your copyright notice in the Description page of Project Settings.


#include "UserSettings/RPGSettings.h"

void URPGSettings::SetGlobalVolume(float Volume)
{
	GlobalVolume = Volume;
	OnVolumeChanged.Broadcast();
}

void URPGSettings::SetMusicVolume(float Volume)
{
	MusicVolume = Volume;
	OnVolumeChanged.Broadcast();
}

void URPGSettings::SetSoundVolume(float Volume)
{
	SoundVolume = Volume;
	OnVolumeChanged.Broadcast();
}
