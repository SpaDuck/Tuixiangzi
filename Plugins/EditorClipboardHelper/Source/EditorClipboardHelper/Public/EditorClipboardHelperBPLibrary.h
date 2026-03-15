// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Kismet/BlueprintFunctionLibrary.h"
#include "EditorClipboardHelperBPLibrary.generated.h"

/**
 * Blueprint 可调用的编辑器剪贴板封装。
 * 仅在编辑器中可用，用于在 Editor Utility Widget 中执行「复制选中 Actor」和「从剪贴板粘贴 Actor」。
 */
UCLASS()
class EDITORCLIPBOARDHELPER_API UEditorClipboardHelperBPLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	/**
	 * 将当前关卡中选中的 Actor 复制到编辑器剪贴板（或剪切）。
	 * 对应引擎 UEditorEngine::CopySelectedActorsToClipboard。
	 * @param WorldContextObject 用于取得编辑中的 World，通常传 Get Editor World 或 Self (在 Editor Utility 中)
	 * @param bShouldCut true = 剪切（复制后删除选中），false = 仅复制
	 * @param bIsMove 若为 true 表示这是一次“移动”操作，剪切的 Actor 会随后被粘贴
	 * @param bWarnAboutReferences 是否在存在可能断裂的引用时弹出警告
	 * @return 是否执行成功（例如有选中 Actor 且 World 有效）
	 */
	UFUNCTION(BlueprintCallable, Category = "Editor|Clipboard", meta = (
		DisplayName = "Copy Selected Actors To Clipboard",
		WorldContext = "WorldContextObject",
		CallInEditor = "true"))
	static bool CopySelectedActorsToClipboard(
		UObject* WorldContextObject,
		bool bShouldCut = false,
		bool bIsMove = false,
		bool bWarnAboutReferences = true);

	/**
	 * 从编辑器剪贴板粘贴 Actor 到当前关卡。
	 * 对应引擎 PasteSelectedActorsFromClipboard。
	 * @param WorldContextObject 用于取得编辑中的 World
	 * @param TransDescription 本次粘贴操作的描述（用于撤销/重做），可传 FText::FromString("Paste") 或空
	 * @param PasteTo 粘贴目标：0 = 世界默认位置，1 = 当前视口/光标位置（具体以引擎 EPasteTo 为准）
	 * @return 是否执行成功
	 */
	UFUNCTION(BlueprintCallable, Category = "Editor|Clipboard", meta = (
		DisplayName = "Paste Actors From Clipboard",
		WorldContext = "WorldContextObject",
		CallInEditor = "true"))
	static bool PasteActorsFromClipboard(
		UObject* WorldContextObject,
		const FText& TransDescription,
		int32 PasteTo = 0);

	/**
	 * 获取系统剪贴板中的文本内容，以 String 形式返回。
	 * 可用于在 Editor Utility 中读取用户复制到剪贴板的文字。
	 * @return 剪贴板中的文本；若剪贴板为空或非文本内容则返回空字符串
	 */
	UFUNCTION(BlueprintCallable, Category = "Editor|Clipboard", meta = (
		DisplayName = "Get Clipboard Text",
		CallInEditor = "true"))
	static FString GetClipboardText();

	/**
	 * 将指定字符串写入系统剪贴板。
	 * 写入后可在任意应用中粘贴（Ctrl+V）。
	 * @param InText 要放入剪贴板的字符串
	 */
	UFUNCTION(BlueprintCallable, Category = "Editor|Clipboard", meta = (
		DisplayName = "Set Clipboard Text",
		CallInEditor = "true"))
	static void SetClipboardText(const FString& InText);
};
