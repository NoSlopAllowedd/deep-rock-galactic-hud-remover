#pragma once

#include "UeApi/Types.h"
#include "UeApi/UeMeta.h"
#include "UeApi/Engine.h"
#include "UeApi/UMG.h"
#include "UeApi/Slate.h"

class IHub;
class IHubContext;
class IHubDataSource;
class IHubMod;
class IHubPageWidget;
class IHubWidget;

class IHubDataSource {
public:
  UE_CLASS("/Game/_ModHub/IHubDataSource", "IHubDataSource_C");
  void SetFloatValue(FGuid SaveID, float Value);
  void Save();

private:
  struct UeMarkers {
    static constexpr bool UeInterfaceMeta = true;
  };
};

class IHubContext {
public:
  UE_CLASS("/Game/_ModHub/IHubContext", "IHubContext_C");
  void WriteLog(FString Title, FString LogContent);
  void SaveDataSource();
  TScriptInterface<IHubDataSource> GetDataSource();
  void GetMod(TScriptInterface<IHubMod>& Mod);
  void GetHub(TScriptInterface<IHub>& Hub);

private:
  struct UeMarkers {
    static constexpr bool UeInterfaceMeta = true;
  };
};

class IHub {
public:
  UE_CLASS("/Game/_ModHub/IHub", "IHub_C");
  void EnableGameplayFeatures();
  int32 GetMaxPlayerCount();
  void WriteLog(FString Title, FString LogContent);
  void GetKeybinding(FName ActionName, FInputChord& Key);
  void RegisterKeybinding(TScriptInterface<IHubMod> Mod, FName ActionName, FText DisplayName,
                          FInputChord DefaultKey);
  void ShowNotification(FString Title, FString Message, int32 Duration);
  void SetOpacity(float Opacity);
  void RefreshPages();
  void SelectPage(TScriptInterface<IHubPageWidget> HubPage);
  void CloseHub();
  void OpenHub();

private:
  struct UeMarkers {
    static constexpr bool UeInterfaceMeta = true;
  };
};

class IHubMod {
public:
  UE_CLASS("/Game/_ModHub/IHubMod", "IHubMod_C");
  void KeybindingChanged(FName ActionName, FInputChord NewKey);
  void MaxPlayersChanged(int32 LobbySize);
  void ModHubClosed();
  void ModHubOpened();
  void ModRegistered(TScriptInterface<IHub> Hub);
  void OnHubContext(const TScriptInterface<IHubContext>& HubContext);
  void GetDataSource(TScriptInterface<IHubDataSource>& DataSource);
  void GetModPages(TArray<TScriptInterface<IHubPageWidget>>& HubPages);
  void GetModInfo(FText& ModName, FText& ModAuthor, FText& ModVersion);

private:
  struct UeMarkers {
    static constexpr bool UeInterfaceMeta = true;
  };
};

class IHubPageWidget {
public:
  UE_CLASS("/Game/_ModHub/IHubPageWidget", "IHubPageWidget_C");
  void HubPageClosed();
  void HubPageOpened();
  void BeginHubPage(const TScriptInterface<IHubContext>& HubContext);
  void GetContainerMode(bool& bStretchToContainer);
  void GetPageInfo(FText& PageName);

private:
  struct UeMarkers {
    static constexpr bool UeInterfaceMeta = true;
  };
};

class IHubWidget {
public:
  UE_CLASS("/Game/_ModHub/IHubWidget", "IHubWidget_C");
  void LoadWidget(const TScriptInterface<IHubContext>& HubContext);

private:
  struct UeMarkers {
    static constexpr bool UeInterfaceMeta = true;
  };
};
