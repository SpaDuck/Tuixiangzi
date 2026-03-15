// Copyright Epic Games, Inc. All Rights Reserved.

#include "EditorClipboardHelperBPLibrary.h"
#include "Editor/EditorEngine.h"
#include "Editor/UnrealEdEngine.h"
#include "Engine/World.h"
#include "Engine/Engine.h"
#include "UnrealEdGlobals.h"
#include "Editor.h"
#include "LevelEditorViewport.h"  // EPasteTo (UE5.5)
#include "HAL/PlatformApplicationMisc.h"

DEFINE_LOG_CATEGORY_STATIC(LogEditorClipboardHelper, Log, All);

bool UEditorClipboardHelperBPLibrary::CopySelectedActorsToClipboard(
	UObject* WorldContextObject,
	bool bShouldCut,
	bool bIsMove,
	bool bWarnAboutReferences)
{
	UWorld* World = nullptr;
	if (WorldContextObject)
	{
		World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::ReturnNull);
	}
	if (!World && GEditor)
	{
		World = GEditor->GetEditorWorldContext().World();
	}
	if (!World || !GEditor)
	{
		UE_LOG(LogEditorClipboardHelper, Warning, TEXT("CopySelectedActorsToClipboard: No valid World or GEditor."));
		return false;
	}

	GEditor->CopySelectedActorsToClipboard(World, bShouldCut, bIsMove, bWarnAboutReferences, nullptr);
	return true;
}

bool UEditorClipboardHelperBPLibrary::PasteActorsFromClipboard(
	UObject* WorldContextObject,
	const FText& TransDescription,
	int32 PasteTo)
{
	UWorld* World = nullptr;
	if (WorldContextObject)
	{
		World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::ReturnNull);
	}
	if (!World && GEditor)
	{
		World = GEditor->GetEditorWorldContext().World();
	}
	if (!World)
	{
		UE_LOG(LogEditorClipboardHelper, Warning, TEXT("PasteActorsFromClipboard: No valid World."));
		return false;
	}

	// EPasteTo: 0 = PasteToWorld, 1 = PasteHere；若引擎版本中枚举在不同头文件，请相应修改 include
	const EPasteTo PasteToEnum = static_cast<EPasteTo>(FMath::Clamp(PasteTo, 0, 1));

	if (GUnrealEd)
	{
		GUnrealEd->PasteSelectedActorsFromClipboard(World, TransDescription, PasteToEnum);
		return true;
	}

	UE_LOG(LogEditorClipboardHelper, Warning, TEXT("PasteActorsFromClipboard: GUnrealEd is null."));
	return false;
}

FString UEditorClipboardHelperBPLibrary::GetClipboardText()
{
	FString OutText;
	FPlatformApplicationMisc::ClipboardPaste(OutText);
	return OutText;
}

void UEditorClipboardHelperBPLibrary::SetClipboardText(const FString& InText)
{
	FPlatformApplicationMisc::ClipboardCopy(*InText);
}
