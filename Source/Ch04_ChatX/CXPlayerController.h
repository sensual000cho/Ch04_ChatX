//CXPlayerController.h

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "CXPlayerController.generated.h"

class UCXChatInput;

/**
 * 
 */
UCLASS()
class CH04_CHATX_API ACXPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	
	UFUNCTION(Client,Reliable)
	void ClientRPCPrintChatMessageString(const FString&InChatMessageString);
	
	UFUNCTION(Server,Reliable)
	void ServerRPCPrintChatMessageString(const FString& InChatMessageString);

	virtual void BeginPlay() override;

	void SetChatMessageString(const FString& InChatMessageString);

	void PrintChatMessageString(const FString& InChatMessageString);

protected:
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UCXChatInput>ChatInputWidgetClass;

	UPROPERTY()
	TObjectPtr<UCXChatInput>ChatInputWidgetInstance;

	FString ChatMessageString;

};
