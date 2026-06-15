//CXPlayerController.cpp


#include "CXPlayerController.h"

#include "UI/CXChatInput.h"
#include "Kismet/KismetSystemLibrary.h"
#include "EngineUtils.h"
#include "Ch04_ChatX.h"
#include "Kismet/GameplayStatics.h"
#include "CXGameModeBase.h"

void ACXPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (IsLocalController() == false)
	{
		return; // 내 컴퓨터가 아니라면, 아래 CreateWidget() 함수호출을 막음.
	}

	FInputModeUIOnly InputModeUIOnly;
	SetInputMode(InputModeUIOnly);

	if (IsValid(ChatInputWidgetClass) == true)
	{
		ChatInputWidgetInstance = CreateWidget<UCXChatInput>(this, ChatInputWidgetClass);
		if (IsValid(ChatInputWidgetInstance) == true)
		{
			ChatInputWidgetInstance->AddToViewport();
		}

	}
}

void ACXPlayerController::SetChatMessageString(const FString& InChatMessageString)
{
	ChatMessageString = InChatMessageString;

	//PrintChatMessageString(ChatMessageString);
	if (IsLocalController() == true)
	{
		ServerRPCPrintChatMessageString(InChatMessageString);
	}

}

void ACXPlayerController::ClientRPCPrintChatMessageString_Implementation(const FString&InChatMessageString)
{
	PrintChatMessageString(InChatMessageString);
}
void ACXPlayerController::ServerRPCPrintChatMessageString_Implementation(const FString& InChatMessageString)
{
	//for (TActorIterator<ACXPlayerController>It(GetWorld()); It; ++It)
	//{
	//	ACXPlayerController* CXPlayerController = *It;
	//	if (IsValid(CXPlayerController = *It))
	//	{
	//		CXPlayerController->ClientRPCPrintChatMessageString(InChatMessageString);
	//	}
	//}
	AGameModeBase* GM = UGameplayStatics::GetGameMode(this);
	if (IsValid(GM) == true)
	{
		ACXGameModeBase* CXGM = Cast<ACXGameModeBase>(GM);
		if (IsValid(CXGM) == true)
		{
			CXGM->PrintChatMessageString(this, InChatMessageString);
		}
	}
}


void ACXPlayerController::PrintChatMessageString(const FString& InChatMessageString)
{
	//UKismetSystemLibrary::PrintString(this, ChatMessageString, true, true, FLinearColor::Red, 5.0f);
	//디버깅용
	//FString NetModeString = ChatXFunctionLibrary::GetNetModeString(this);
	//FString CombinedMessageString = FString::Printf(TEXT("%s:%s"), *NetModeString, *InChatMessageString);
	//ChatXFunctionLibrary::MyPrintString(this, CombinedMessageString, 10.0f);

	ChatXFunctionLibrary::MyPrintString(this, InChatMessageString, 10.0f);
}
