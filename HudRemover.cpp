#include "UeApi/Types.h"

#include "UeApi/Engine.h"
#include "UeApi/FSD.h"
#include "UeApi/UMG.h"
#include "UeApi/Game/ABP_HUD_SpaceRig.h"
#include "UeApi/Game/UHUD_Main.h"
#include "UeApi/Game/UHUD_CrosshairManager.h"
#include "UeApi/Game/UHUD_MutatorsAndWarnings_3.h"
#include "UeApi/Game/UHUD_Altimeter.h"
#include "UeApi/Game/UHUD_Flares.h"
#include "UeApi/Game/UHUD_Flashlight.h"
#include "UeApi/Game/UHUD_Grenades.h"
#include "UeApi/Game/UHUD_ObjectivesBox.h"
#include "UeApi/Game/UHUD_Oxygen.h"
#include "UeApi/Game/UHUD_PlayerInfo.h"
#include "UeApi/Game/UHUD_PlayerPerks.h"
#include "UeApi/Game/UHUD_Radar2.h"
#include "UeApi/Game/UHUD_Resources_Player.h"
#include "UeApi/Game/UHUD_Resources_Player_Icon.h"
#include "UeApi/Game/UHUD_Seed.h"
#include "UeApi/Game/UHUD_SpaceRig.h"
#include "UeApi/Game/UHUD_TeamDisplay_Small.h"
#include "UeApi/Game/UITEM_SpaceRig_PlayerRank.h"
#include "UeApi/Game/UScreen_CharacterInfo.h"
#include "UeApi/Game/UI_TeamDisplay.h"
#include "UeApi/Game/UHUD_CrossHair_BasicDot.h"
#include "ModHubApiImport.h"

UE_MOD_PACKAGE("/Game/_OLEDHUDRemover");

class HudRemover;

class HudRemoverSettings : public USaveGame {
public:
  bool AutoHideCrosshair = true;
  float CrosshairIdleDelay = 5.0f;
  bool CrosshairIdleDelayDefaultMigrated = false;
  bool ShowMutatorIcon = true;
  bool ShowPlayerIcon = true;
  bool KeepPlayerVitalsWhenIconHidden = false;
  bool ShowAmmoCount = true;
  bool KeepAmmoAndSpecialCount = false;
  bool ShowOtherPlayerIcons = true;
  bool ShowSpaceRigTopRight = true;
  bool ShowSpaceRigTopLeft = true;
  bool ShowPlayerResources = true;
  bool DynamicPlayerResources = false;
  float ResourceVisibleSeconds = 3.0f;
  bool ShowHudWhenUsingLaserPointer = true;
  bool ShowHudWhenUsingLaserPointerDefaultMigrated = false;
  bool ShowMainAndSecondaryObjectives = true;
  bool DynamicObjectives = false;
  float ObjectiveVisibleSeconds = 3.0f;
  bool ShowCompass = true;
  float OxygenShowThresholdPercent = 50.0f;
};

class HudRemoverSettingsPage : public UUserWidget, public IHubPageWidget {
  UE_WIDGET(UBorder, Root);
  UE_WIDGET(UBorder, Panel);
  UE_WIDGET(UScrollBox, Content);
  UE_WIDGET(UVerticalBox, Rows);
  UE_WIDGET(UTextBlock, Heading);
  UE_WIDGET(UTextBlock, CrosshairSection);
  UE_WIDGET(UTextBlock, MissionSection);
  UE_WIDGET(UTextBlock, AmmoCountSection);
  UE_WIDGET(UTextBlock, PlayerSection);
  UE_WIDGET(UTextBlock, SpaceRigSection);
  UE_WIDGET(UTextBlock, ResourcesSection);
  UE_WIDGET(UHorizontalBox, AutoHideRow);
  UE_WIDGET(UHorizontalBox, IdleDelayRow);
  UE_WIDGET(UHorizontalBox, MutatorRow);
  UE_WIDGET(UHorizontalBox, ObjectivesRow);
  UE_WIDGET(UHorizontalBox, DynamicObjectivesRow);
  UE_WIDGET(UHorizontalBox, ObjectiveVisibleSecondsRow);
  UE_WIDGET(UHorizontalBox, CompassRow);
  UE_WIDGET(UHorizontalBox, OxygenThresholdRow);
  UE_WIDGET(UHorizontalBox, ShowAmmoCountRow);
  UE_WIDGET(UHorizontalBox, KeepAmmoAndSpecialCountRow);
  UE_WIDGET(UHorizontalBox, PlayerIconRow);
  UE_WIDGET(UHorizontalBox, KeepPlayerVitalsRow);
  UE_WIDGET(UHorizontalBox, OtherPlayersRow);
  UE_WIDGET(UHorizontalBox, SpaceRigTopRightRow);
  UE_WIDGET(UHorizontalBox, SpaceRigTopLeftRow);
  UE_WIDGET(UHorizontalBox, PlayerResourcesRow);
  UE_WIDGET(UHorizontalBox, DynamicResourcesRow);
  UE_WIDGET(UHorizontalBox, ResourceVisibleSecondsRow);
  UE_WIDGET(UHorizontalBox, LaserPointerHudRow);
  UE_WIDGET(UTextBlock, AutoHideLabel);
  UE_WIDGET(UCheckBox, AutoHide);
  UE_WIDGET(UTextBlock, IdleDelayLabel);
  UE_WIDGET(USpinBox, IdleDelay);
  UE_WIDGET(UTextBlock, MutatorLabel);
  UE_WIDGET(UCheckBox, Mutator);
  UE_WIDGET(UTextBlock, ObjectivesLabel);
  UE_WIDGET(UCheckBox, Objectives);
  UE_WIDGET(UTextBlock, DynamicObjectivesLabel);
  UE_WIDGET(UCheckBox, DynamicObjectives);
  UE_WIDGET(UTextBlock, ObjectiveVisibleSecondsLabel);
  UE_WIDGET(USpinBox, ObjectiveVisibleSeconds);
  UE_WIDGET(UTextBlock, CompassLabel);
  UE_WIDGET(UCheckBox, Compass);
  UE_WIDGET(UTextBlock, OxygenThresholdLabel);
  UE_WIDGET(USpinBox, OxygenThreshold);
  UE_WIDGET(UTextBlock, ShowAmmoCountLabel);
  UE_WIDGET(UCheckBox, ShowAmmoCount);
  UE_WIDGET(UTextBlock, KeepAmmoAndSpecialCountLabel);
  UE_WIDGET(UCheckBox, KeepAmmoAndSpecialCount);
  UE_WIDGET(UTextBlock, PlayerIconLabel);
  UE_WIDGET(UCheckBox, PlayerIcon);
  UE_WIDGET(UTextBlock, KeepPlayerVitalsLabel);
  UE_WIDGET(UCheckBox, KeepPlayerVitals);
  UE_WIDGET(UTextBlock, OtherPlayersLabel);
  UE_WIDGET(UCheckBox, OtherPlayers);
  UE_WIDGET(UTextBlock, SpaceRigTopRightLabel);
  UE_WIDGET(UCheckBox, SpaceRigTopRight);
  UE_WIDGET(UTextBlock, SpaceRigTopLeftLabel);
  UE_WIDGET(UCheckBox, SpaceRigTopLeft);
  UE_WIDGET(UTextBlock, PlayerResourcesLabel);
  UE_WIDGET(UCheckBox, PlayerResources);
  UE_WIDGET(UTextBlock, DynamicResourcesLabel);
  UE_WIDGET(UCheckBox, DynamicResources);
  UE_WIDGET(UTextBlock, ResourceVisibleSecondsLabel);
  UE_WIDGET(USpinBox, ResourceVisibleSeconds);
  UE_WIDGET(UTextBlock, LaserPointerHudLabel);
  UE_WIDGET(UCheckBox, LaserPointerHud);

  friend class HudRemover;
  HudRemover* Mod = nullptr;
  bool Initializing = false;

public:
  HudRemoverSettingsPage() {
    Root->SetBrushColor(FLinearColor(0.76f, 0.40f, 0.0f, 1.0f));
    Root->SetPadding(FMargin(2.0f, 2.0f, 2.0f, 2.0f));
    Root->SetContent(Panel);
    Panel->SetBrushColor(FLinearColor(0.012f, 0.012f, 0.012f, 1.0f));
    Panel->SetPadding(FMargin(16.0f, 12.0f, 16.0f, 12.0f));
    Panel->SetContent(Content);
    Content->AddChild(Rows);

    Heading->SetText(FText("(UI) HUD REMOVER"));
    Heading->SetColorAndOpacity(
        FSlateColor(FLinearColor(0.85f, 0.48f, 0.0f, 1.0f),
                    ESlateColorStylingMode::UseColor_Specified));
    Rows->AddChildToVerticalBox(Heading)->SetPadding(FMargin(8.0f, 2.0f, 8.0f, 8.0f));

    LaserPointerHudLabel->SetText(FText("Show HUD When Using Laser Pointer"));
    LaserPointerHudLabel->SetAutoWrapText(true);
    LaserPointerHudLabel->SetColorAndOpacity(
        FSlateColor(FLinearColor(0.62f, 0.62f, 0.62f, 1.0f),
                    ESlateColorStylingMode::UseColor_Specified));
    UHorizontalBoxSlot* LaserPointerHudLabelSlot =
        LaserPointerHudRow->AddChildToHorizontalBox(LaserPointerHudLabel);
    LaserPointerHudLabelSlot->SetSize(FSlateChildSize(0.55f, ESlateSizeRule::Fill));
    LaserPointerHudLabelSlot->SetPadding(FMargin(8.0f, 4.0f, 8.0f, 4.0f));
    LaserPointerHudLabelSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Center);
    UHorizontalBoxSlot* LaserPointerHudControlSlot =
        LaserPointerHudRow->AddChildToHorizontalBox(LaserPointerHud);
    LaserPointerHudControlSlot->SetSize(FSlateChildSize(0.45f, ESlateSizeRule::Fill));
    LaserPointerHudControlSlot->SetPadding(FMargin(8.0f, 4.0f, 8.0f, 4.0f));
    LaserPointerHudControlSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Center);
    Rows->AddChildToVerticalBox(LaserPointerHudRow)->SetPadding(
        FMargin(0.0f, 1.0f, 0.0f, 1.0f));
    LaserPointerHud->OnCheckStateChanged.Add(
        this, &HudRemoverSettingsPage::LaserPointerHudChanged);

    CrosshairSection->SetText(FText("CROSSHAIR"));
    CrosshairSection->SetColorAndOpacity(
        FSlateColor(FLinearColor(0.85f, 0.48f, 0.0f, 1.0f),
                    ESlateColorStylingMode::UseColor_Specified));
    Rows->AddChildToVerticalBox(CrosshairSection)->SetPadding(FMargin(8.0f, 10.0f, 8.0f, 3.0f));
    AutoHideLabel->SetText(FText("Auto-Hide Crosshair While Idle"));
    AutoHideLabel->SetAutoWrapText(true);
    AutoHideLabel->SetColorAndOpacity(
        FSlateColor(FLinearColor(0.62f, 0.62f, 0.62f, 1.0f),
                    ESlateColorStylingMode::UseColor_Specified));
    UHorizontalBoxSlot* AutoHideLabelSlot = AutoHideRow->AddChildToHorizontalBox(AutoHideLabel);
    AutoHideLabelSlot->SetSize(FSlateChildSize(0.55f, ESlateSizeRule::Fill));
    AutoHideLabelSlot->SetPadding(FMargin(8.0f, 4.0f, 8.0f, 4.0f));
    AutoHideLabelSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Center);
    UHorizontalBoxSlot* AutoHideControlSlot = AutoHideRow->AddChildToHorizontalBox(AutoHide);
    AutoHideControlSlot->SetSize(FSlateChildSize(0.45f, ESlateSizeRule::Fill));
    AutoHideControlSlot->SetPadding(FMargin(8.0f, 4.0f, 8.0f, 4.0f));
    AutoHideControlSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Center);
    Rows->AddChildToVerticalBox(AutoHideRow)->SetPadding(FMargin(0.0f, 1.0f, 0.0f, 1.0f));
    AutoHide->OnCheckStateChanged.Add(this, &HudRemoverSettingsPage::AutoHideChanged);

    IdleDelayLabel->SetText(FText("Hide After (Seconds)"));
    IdleDelayLabel->SetAutoWrapText(true);
    IdleDelayLabel->SetColorAndOpacity(
        FSlateColor(FLinearColor(0.62f, 0.62f, 0.62f, 1.0f),
                    ESlateColorStylingMode::UseColor_Specified));
    UHorizontalBoxSlot* IdleDelayLabelSlot = IdleDelayRow->AddChildToHorizontalBox(IdleDelayLabel);
    IdleDelayLabelSlot->SetSize(FSlateChildSize(0.55f, ESlateSizeRule::Fill));
    IdleDelayLabelSlot->SetPadding(FMargin(8.0f, 4.0f, 8.0f, 4.0f));
    IdleDelayLabelSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Center);
    UHorizontalBoxSlot* IdleDelayControlSlot = IdleDelayRow->AddChildToHorizontalBox(IdleDelay);
    IdleDelayControlSlot->SetSize(FSlateChildSize(0.45f, ESlateSizeRule::Fill));
    IdleDelayControlSlot->SetPadding(FMargin(8.0f, 4.0f, 8.0f, 4.0f));
    IdleDelayControlSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Center);
    Rows->AddChildToVerticalBox(IdleDelayRow)->SetPadding(FMargin(0.0f, 1.0f, 0.0f, 1.0f));
    IdleDelay->SetMinValue(0.5f);
    IdleDelay->SetMaxValue(60.0f);
    IdleDelay->SetValue(5.0f);
    IdleDelay->SetMinFractionalDigits(1);
    IdleDelay->SetMaxFractionalDigits(1);
    IdleDelay->SetForegroundColor(
        FSlateColor(FLinearColor(0.85f, 0.48f, 0.0f, 1.0f),
                    ESlateColorStylingMode::UseColor_Specified));
    IdleDelay->OnValueChanged.Add(this, &HudRemoverSettingsPage::IdleDelayChanged);

    MissionSection->SetText(FText("MISSION HUD"));
    MissionSection->SetColorAndOpacity(
        FSlateColor(FLinearColor(0.85f, 0.48f, 0.0f, 1.0f),
                    ESlateColorStylingMode::UseColor_Specified));
    Rows->AddChildToVerticalBox(MissionSection)->SetPadding(FMargin(8.0f, 10.0f, 8.0f, 3.0f));
    MutatorLabel->SetText(FText("Show Mutators, Warnings, and Anomalies"));
    MutatorLabel->SetAutoWrapText(true);
    MutatorLabel->SetColorAndOpacity(
        FSlateColor(FLinearColor(0.62f, 0.62f, 0.62f, 1.0f),
                    ESlateColorStylingMode::UseColor_Specified));
    UHorizontalBoxSlot* MutatorLabelSlot = MutatorRow->AddChildToHorizontalBox(MutatorLabel);
    MutatorLabelSlot->SetSize(FSlateChildSize(0.55f, ESlateSizeRule::Fill));
    MutatorLabelSlot->SetPadding(FMargin(8.0f, 4.0f, 8.0f, 4.0f));
    MutatorLabelSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Center);
    UHorizontalBoxSlot* MutatorControlSlot = MutatorRow->AddChildToHorizontalBox(Mutator);
    MutatorControlSlot->SetSize(FSlateChildSize(0.45f, ESlateSizeRule::Fill));
    MutatorControlSlot->SetPadding(FMargin(8.0f, 4.0f, 8.0f, 4.0f));
    MutatorControlSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Center);
    Rows->AddChildToVerticalBox(MutatorRow)->SetPadding(FMargin(0.0f, 1.0f, 0.0f, 1.0f));
    Mutator->OnCheckStateChanged.Add(this, &HudRemoverSettingsPage::MutatorChanged);

    ObjectivesLabel->SetText(FText("Show Objectives and Mission Indicator"));
    ObjectivesLabel->SetAutoWrapText(true);
    ObjectivesLabel->SetColorAndOpacity(
        FSlateColor(FLinearColor(0.62f, 0.62f, 0.62f, 1.0f),
                    ESlateColorStylingMode::UseColor_Specified));
    UHorizontalBoxSlot* ObjectivesLabelSlot = ObjectivesRow->AddChildToHorizontalBox(ObjectivesLabel);
    ObjectivesLabelSlot->SetSize(FSlateChildSize(0.55f, ESlateSizeRule::Fill));
    ObjectivesLabelSlot->SetPadding(FMargin(8.0f, 4.0f, 8.0f, 4.0f));
    ObjectivesLabelSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Center);
    UHorizontalBoxSlot* ObjectivesControlSlot = ObjectivesRow->AddChildToHorizontalBox(Objectives);
    ObjectivesControlSlot->SetSize(FSlateChildSize(0.45f, ESlateSizeRule::Fill));
    ObjectivesControlSlot->SetPadding(FMargin(8.0f, 4.0f, 8.0f, 4.0f));
    ObjectivesControlSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Center);
    Rows->AddChildToVerticalBox(ObjectivesRow)->SetPadding(FMargin(0.0f, 1.0f, 0.0f, 1.0f));
    Objectives->OnCheckStateChanged.Add(this, &HudRemoverSettingsPage::ObjectivesChanged);

    DynamicObjectivesLabel->SetText(FText("Dynamic Mission Objectives"));
    DynamicObjectivesLabel->SetAutoWrapText(true);
    DynamicObjectivesLabel->SetColorAndOpacity(
        FSlateColor(FLinearColor(0.62f, 0.62f, 0.62f, 1.0f),
                    ESlateColorStylingMode::UseColor_Specified));
    UHorizontalBoxSlot* DynamicObjectivesLabelSlot =
        DynamicObjectivesRow->AddChildToHorizontalBox(DynamicObjectivesLabel);
    DynamicObjectivesLabelSlot->SetSize(FSlateChildSize(0.55f, ESlateSizeRule::Fill));
    DynamicObjectivesLabelSlot->SetPadding(FMargin(8.0f, 4.0f, 8.0f, 4.0f));
    DynamicObjectivesLabelSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Center);
    UHorizontalBoxSlot* DynamicObjectivesControlSlot =
        DynamicObjectivesRow->AddChildToHorizontalBox(DynamicObjectives);
    DynamicObjectivesControlSlot->SetSize(FSlateChildSize(0.45f, ESlateSizeRule::Fill));
    DynamicObjectivesControlSlot->SetPadding(FMargin(8.0f, 4.0f, 8.0f, 4.0f));
    DynamicObjectivesControlSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Center);
    Rows->AddChildToVerticalBox(DynamicObjectivesRow)->SetPadding(
        FMargin(0.0f, 1.0f, 0.0f, 1.0f));
    DynamicObjectives->OnCheckStateChanged.Add(
        this, &HudRemoverSettingsPage::DynamicObjectivesChanged);

    ObjectiveVisibleSecondsLabel->SetText(FText("Keep Objectives Visible (Seconds)"));
    ObjectiveVisibleSecondsLabel->SetAutoWrapText(true);
    ObjectiveVisibleSecondsLabel->SetColorAndOpacity(
        FSlateColor(FLinearColor(0.62f, 0.62f, 0.62f, 1.0f),
                    ESlateColorStylingMode::UseColor_Specified));
    UHorizontalBoxSlot* ObjectiveVisibleSecondsLabelSlot =
        ObjectiveVisibleSecondsRow->AddChildToHorizontalBox(ObjectiveVisibleSecondsLabel);
    ObjectiveVisibleSecondsLabelSlot->SetSize(FSlateChildSize(0.55f, ESlateSizeRule::Fill));
    ObjectiveVisibleSecondsLabelSlot->SetPadding(FMargin(8.0f, 4.0f, 8.0f, 4.0f));
    ObjectiveVisibleSecondsLabelSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Center);
    UHorizontalBoxSlot* ObjectiveVisibleSecondsControlSlot =
        ObjectiveVisibleSecondsRow->AddChildToHorizontalBox(ObjectiveVisibleSeconds);
    ObjectiveVisibleSecondsControlSlot->SetSize(FSlateChildSize(0.45f, ESlateSizeRule::Fill));
    ObjectiveVisibleSecondsControlSlot->SetPadding(FMargin(8.0f, 4.0f, 8.0f, 4.0f));
    ObjectiveVisibleSecondsControlSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Center);
    Rows->AddChildToVerticalBox(ObjectiveVisibleSecondsRow)->SetPadding(
        FMargin(0.0f, 1.0f, 0.0f, 1.0f));
    ObjectiveVisibleSeconds->SetMinValue(0.5f);
    ObjectiveVisibleSeconds->SetMaxValue(60.0f);
    ObjectiveVisibleSeconds->SetMinFractionalDigits(1);
    ObjectiveVisibleSeconds->SetMaxFractionalDigits(1);
    ObjectiveVisibleSeconds->SetValue(3.0f);
    ObjectiveVisibleSeconds->SetForegroundColor(
        FSlateColor(FLinearColor(0.85f, 0.48f, 0.0f, 1.0f),
                    ESlateColorStylingMode::UseColor_Specified));
    ObjectiveVisibleSeconds->OnValueChanged.Add(
        this, &HudRemoverSettingsPage::ObjectiveVisibleSecondsChanged);

    CompassLabel->SetText(FText("Show Compass"));
    CompassLabel->SetAutoWrapText(true);
    CompassLabel->SetColorAndOpacity(
        FSlateColor(FLinearColor(0.62f, 0.62f, 0.62f, 1.0f),
                    ESlateColorStylingMode::UseColor_Specified));
    UHorizontalBoxSlot* CompassLabelSlot = CompassRow->AddChildToHorizontalBox(CompassLabel);
    CompassLabelSlot->SetSize(FSlateChildSize(0.55f, ESlateSizeRule::Fill));
    CompassLabelSlot->SetPadding(FMargin(8.0f, 4.0f, 8.0f, 4.0f));
    CompassLabelSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Center);
    UHorizontalBoxSlot* CompassControlSlot = CompassRow->AddChildToHorizontalBox(Compass);
    CompassControlSlot->SetSize(FSlateChildSize(0.45f, ESlateSizeRule::Fill));
    CompassControlSlot->SetPadding(FMargin(8.0f, 4.0f, 8.0f, 4.0f));
    CompassControlSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Center);
    Rows->AddChildToVerticalBox(CompassRow)->SetPadding(FMargin(0.0f, 1.0f, 0.0f, 1.0f));
    Compass->OnCheckStateChanged.Add(this, &HudRemoverSettingsPage::CompassChanged);

    OxygenThresholdLabel->SetText(FText("Show O2 Below (%)"));
    OxygenThresholdLabel->SetAutoWrapText(true);
    OxygenThresholdLabel->SetColorAndOpacity(
        FSlateColor(FLinearColor(0.62f, 0.62f, 0.62f, 1.0f),
                    ESlateColorStylingMode::UseColor_Specified));
    UHorizontalBoxSlot* OxygenThresholdLabelSlot =
        OxygenThresholdRow->AddChildToHorizontalBox(OxygenThresholdLabel);
    OxygenThresholdLabelSlot->SetSize(FSlateChildSize(0.55f, ESlateSizeRule::Fill));
    OxygenThresholdLabelSlot->SetPadding(FMargin(8.0f, 4.0f, 8.0f, 4.0f));
    OxygenThresholdLabelSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Center);
    UHorizontalBoxSlot* OxygenThresholdControlSlot =
        OxygenThresholdRow->AddChildToHorizontalBox(OxygenThreshold);
    OxygenThresholdControlSlot->SetSize(FSlateChildSize(0.45f, ESlateSizeRule::Fill));
    OxygenThresholdControlSlot->SetPadding(FMargin(8.0f, 4.0f, 8.0f, 4.0f));
    OxygenThresholdControlSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Center);
    Rows->AddChildToVerticalBox(OxygenThresholdRow)->SetPadding(FMargin(0.0f, 1.0f, 0.0f, 1.0f));
    OxygenThreshold->SetMinValue(0.0f);
    OxygenThreshold->SetMaxValue(100.0f);
    OxygenThreshold->SetMinFractionalDigits(0);
    OxygenThreshold->SetMaxFractionalDigits(0);
    OxygenThreshold->SetValue(50.0f);
    OxygenThreshold->SetForegroundColor(
        FSlateColor(FLinearColor(0.85f, 0.48f, 0.0f, 1.0f),
                    ESlateColorStylingMode::UseColor_Specified));
    OxygenThreshold->OnValueChanged.Add(
        this, &HudRemoverSettingsPage::OxygenThresholdChanged);

    AmmoCountSection->SetText(FText("AMMO COUNT"));
    AmmoCountSection->SetColorAndOpacity(
        FSlateColor(FLinearColor(0.85f, 0.48f, 0.0f, 1.0f),
                    ESlateColorStylingMode::UseColor_Specified));
    Rows->AddChildToVerticalBox(AmmoCountSection)->SetPadding(FMargin(8.0f, 10.0f, 8.0f, 3.0f));
    ShowAmmoCountLabel->SetText(FText("Show Ammo Count"));
    ShowAmmoCountLabel->SetAutoWrapText(true);
    ShowAmmoCountLabel->SetColorAndOpacity(
        FSlateColor(FLinearColor(0.62f, 0.62f, 0.62f, 1.0f),
                    ESlateColorStylingMode::UseColor_Specified));
    UHorizontalBoxSlot* ShowAmmoCountLabelSlot =
        ShowAmmoCountRow->AddChildToHorizontalBox(ShowAmmoCountLabel);
    ShowAmmoCountLabelSlot->SetSize(FSlateChildSize(0.55f, ESlateSizeRule::Fill));
    ShowAmmoCountLabelSlot->SetPadding(FMargin(8.0f, 4.0f, 8.0f, 4.0f));
    ShowAmmoCountLabelSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Center);
    UHorizontalBoxSlot* ShowAmmoCountControlSlot =
        ShowAmmoCountRow->AddChildToHorizontalBox(ShowAmmoCount);
    ShowAmmoCountControlSlot->SetSize(FSlateChildSize(0.45f, ESlateSizeRule::Fill));
    ShowAmmoCountControlSlot->SetPadding(FMargin(8.0f, 4.0f, 8.0f, 4.0f));
    ShowAmmoCountControlSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Center);
    Rows->AddChildToVerticalBox(ShowAmmoCountRow)->SetPadding(FMargin(0.0f, 1.0f, 0.0f, 1.0f));
    ShowAmmoCount->OnCheckStateChanged.Add(
        this, &HudRemoverSettingsPage::ShowAmmoCountChanged);

    KeepAmmoAndSpecialCountLabel->SetText(FText("Keep Ammo and Special Count"));
    KeepAmmoAndSpecialCountLabel->SetAutoWrapText(true);
    KeepAmmoAndSpecialCountLabel->SetColorAndOpacity(
        FSlateColor(FLinearColor(0.62f, 0.62f, 0.62f, 1.0f),
                    ESlateColorStylingMode::UseColor_Specified));
    UHorizontalBoxSlot* KeepAmmoAndSpecialCountLabelSlot =
        KeepAmmoAndSpecialCountRow->AddChildToHorizontalBox(KeepAmmoAndSpecialCountLabel);
    KeepAmmoAndSpecialCountLabelSlot->SetSize(FSlateChildSize(0.55f, ESlateSizeRule::Fill));
    KeepAmmoAndSpecialCountLabelSlot->SetPadding(FMargin(8.0f, 4.0f, 8.0f, 4.0f));
    KeepAmmoAndSpecialCountLabelSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Center);
    UHorizontalBoxSlot* KeepAmmoAndSpecialCountControlSlot =
        KeepAmmoAndSpecialCountRow->AddChildToHorizontalBox(KeepAmmoAndSpecialCount);
    KeepAmmoAndSpecialCountControlSlot->SetSize(FSlateChildSize(0.45f, ESlateSizeRule::Fill));
    KeepAmmoAndSpecialCountControlSlot->SetPadding(FMargin(8.0f, 4.0f, 8.0f, 4.0f));
    KeepAmmoAndSpecialCountControlSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Center);
    Rows->AddChildToVerticalBox(KeepAmmoAndSpecialCountRow)->SetPadding(
        FMargin(0.0f, 1.0f, 0.0f, 1.0f));
    KeepAmmoAndSpecialCount->OnCheckStateChanged.Add(
        this, &HudRemoverSettingsPage::KeepAmmoAndSpecialCountChanged);

    PlayerSection->SetText(FText("PLAYER HUD"));
    PlayerSection->SetColorAndOpacity(
        FSlateColor(FLinearColor(0.85f, 0.48f, 0.0f, 1.0f),
                    ESlateColorStylingMode::UseColor_Specified));
    Rows->AddChildToVerticalBox(PlayerSection)->SetPadding(FMargin(8.0f, 10.0f, 8.0f, 3.0f));
    PlayerIconLabel->SetText(FText("Show Your Player Icon"));
    PlayerIconLabel->SetAutoWrapText(true);
    PlayerIconLabel->SetColorAndOpacity(
        FSlateColor(FLinearColor(0.62f, 0.62f, 0.62f, 1.0f),
                    ESlateColorStylingMode::UseColor_Specified));
    UHorizontalBoxSlot* PlayerIconLabelSlot = PlayerIconRow->AddChildToHorizontalBox(PlayerIconLabel);
    PlayerIconLabelSlot->SetSize(FSlateChildSize(0.55f, ESlateSizeRule::Fill));
    PlayerIconLabelSlot->SetPadding(FMargin(8.0f, 4.0f, 8.0f, 4.0f));
    PlayerIconLabelSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Center);
    UHorizontalBoxSlot* PlayerIconControlSlot = PlayerIconRow->AddChildToHorizontalBox(PlayerIcon);
    PlayerIconControlSlot->SetSize(FSlateChildSize(0.45f, ESlateSizeRule::Fill));
    PlayerIconControlSlot->SetPadding(FMargin(8.0f, 4.0f, 8.0f, 4.0f));
    PlayerIconControlSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Center);
    Rows->AddChildToVerticalBox(PlayerIconRow)->SetPadding(FMargin(0.0f, 1.0f, 0.0f, 1.0f));
    PlayerIcon->OnCheckStateChanged.Add(this, &HudRemoverSettingsPage::PlayerIconChanged);

    KeepPlayerVitalsLabel->SetText(FText("Keep Health, Shield, and Perks When Icon Is Hidden"));
    KeepPlayerVitalsLabel->SetAutoWrapText(true);
    KeepPlayerVitalsLabel->SetColorAndOpacity(
        FSlateColor(FLinearColor(0.62f, 0.62f, 0.62f, 1.0f),
                    ESlateColorStylingMode::UseColor_Specified));
    UHorizontalBoxSlot* KeepPlayerVitalsLabelSlot =
        KeepPlayerVitalsRow->AddChildToHorizontalBox(KeepPlayerVitalsLabel);
    KeepPlayerVitalsLabelSlot->SetSize(FSlateChildSize(0.55f, ESlateSizeRule::Fill));
    KeepPlayerVitalsLabelSlot->SetPadding(FMargin(8.0f, 4.0f, 8.0f, 4.0f));
    KeepPlayerVitalsLabelSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Center);
    UHorizontalBoxSlot* KeepPlayerVitalsControlSlot =
        KeepPlayerVitalsRow->AddChildToHorizontalBox(KeepPlayerVitals);
    KeepPlayerVitalsControlSlot->SetSize(FSlateChildSize(0.45f, ESlateSizeRule::Fill));
    KeepPlayerVitalsControlSlot->SetPadding(FMargin(8.0f, 4.0f, 8.0f, 4.0f));
    KeepPlayerVitalsControlSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Center);
    Rows->AddChildToVerticalBox(KeepPlayerVitalsRow)->SetPadding(FMargin(0.0f, 1.0f, 0.0f, 1.0f));
    KeepPlayerVitals->OnCheckStateChanged.Add(
        this, &HudRemoverSettingsPage::KeepPlayerVitalsChanged);

    OtherPlayersLabel->SetText(FText("Show Other Players and Bosco"));
    OtherPlayersLabel->SetAutoWrapText(true);
    OtherPlayersLabel->SetColorAndOpacity(
        FSlateColor(FLinearColor(0.62f, 0.62f, 0.62f, 1.0f),
                    ESlateColorStylingMode::UseColor_Specified));
    UHorizontalBoxSlot* OtherPlayersLabelSlot =
        OtherPlayersRow->AddChildToHorizontalBox(OtherPlayersLabel);
    OtherPlayersLabelSlot->SetSize(FSlateChildSize(0.55f, ESlateSizeRule::Fill));
    OtherPlayersLabelSlot->SetPadding(FMargin(8.0f, 4.0f, 8.0f, 4.0f));
    OtherPlayersLabelSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Center);
    UHorizontalBoxSlot* OtherPlayersControlSlot = OtherPlayersRow->AddChildToHorizontalBox(OtherPlayers);
    OtherPlayersControlSlot->SetSize(FSlateChildSize(0.45f, ESlateSizeRule::Fill));
    OtherPlayersControlSlot->SetPadding(FMargin(8.0f, 4.0f, 8.0f, 4.0f));
    OtherPlayersControlSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Center);
    Rows->AddChildToVerticalBox(OtherPlayersRow)->SetPadding(FMargin(0.0f, 1.0f, 0.0f, 1.0f));
    OtherPlayers->OnCheckStateChanged.Add(this, &HudRemoverSettingsPage::OtherPlayersChanged);

    SpaceRigSection->SetText(FText("SPACE RIG"));
    SpaceRigSection->SetColorAndOpacity(
        FSlateColor(FLinearColor(0.85f, 0.48f, 0.0f, 1.0f),
                    ESlateColorStylingMode::UseColor_Specified));
    Rows->AddChildToVerticalBox(SpaceRigSection)->SetPadding(FMargin(8.0f, 10.0f, 8.0f, 3.0f));
    SpaceRigTopRightLabel->SetText(FText("(Space Rig) Player Level"));
    SpaceRigTopRightLabel->SetAutoWrapText(true);
    SpaceRigTopRightLabel->SetColorAndOpacity(
        FSlateColor(FLinearColor(0.62f, 0.62f, 0.62f, 1.0f),
                    ESlateColorStylingMode::UseColor_Specified));
    UHorizontalBoxSlot* SpaceRigTopRightLabelSlot =
        SpaceRigTopRightRow->AddChildToHorizontalBox(SpaceRigTopRightLabel);
    SpaceRigTopRightLabelSlot->SetSize(FSlateChildSize(0.55f, ESlateSizeRule::Fill));
    SpaceRigTopRightLabelSlot->SetPadding(FMargin(8.0f, 4.0f, 8.0f, 4.0f));
    SpaceRigTopRightLabelSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Center);
    UHorizontalBoxSlot* SpaceRigTopRightControlSlot =
        SpaceRigTopRightRow->AddChildToHorizontalBox(SpaceRigTopRight);
    SpaceRigTopRightControlSlot->SetSize(FSlateChildSize(0.45f, ESlateSizeRule::Fill));
    SpaceRigTopRightControlSlot->SetPadding(FMargin(8.0f, 4.0f, 8.0f, 4.0f));
    SpaceRigTopRightControlSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Center);
    Rows->AddChildToVerticalBox(SpaceRigTopRightRow)->SetPadding(FMargin(0.0f, 1.0f, 0.0f, 1.0f));
    SpaceRigTopRight->OnCheckStateChanged.Add(this, &HudRemoverSettingsPage::SpaceRigTopRightChanged);

    SpaceRigTopLeftLabel->SetText(FText("(Space Rig) Character Icon"));
    SpaceRigTopLeftLabel->SetAutoWrapText(true);
    SpaceRigTopLeftLabel->SetColorAndOpacity(
        FSlateColor(FLinearColor(0.62f, 0.62f, 0.62f, 1.0f),
                    ESlateColorStylingMode::UseColor_Specified));
    UHorizontalBoxSlot* SpaceRigTopLeftLabelSlot =
        SpaceRigTopLeftRow->AddChildToHorizontalBox(SpaceRigTopLeftLabel);
    SpaceRigTopLeftLabelSlot->SetSize(FSlateChildSize(0.55f, ESlateSizeRule::Fill));
    SpaceRigTopLeftLabelSlot->SetPadding(FMargin(8.0f, 4.0f, 8.0f, 4.0f));
    SpaceRigTopLeftLabelSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Center);
    UHorizontalBoxSlot* SpaceRigTopLeftControlSlot =
        SpaceRigTopLeftRow->AddChildToHorizontalBox(SpaceRigTopLeft);
    SpaceRigTopLeftControlSlot->SetSize(FSlateChildSize(0.45f, ESlateSizeRule::Fill));
    SpaceRigTopLeftControlSlot->SetPadding(FMargin(8.0f, 4.0f, 8.0f, 4.0f));
    SpaceRigTopLeftControlSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Center);
    Rows->AddChildToVerticalBox(SpaceRigTopLeftRow)->SetPadding(FMargin(0.0f, 1.0f, 0.0f, 1.0f));
    SpaceRigTopLeft->OnCheckStateChanged.Add(this, &HudRemoverSettingsPage::SpaceRigTopLeftChanged);

    ResourcesSection->SetText(FText("RESOURCES"));
    ResourcesSection->SetColorAndOpacity(
        FSlateColor(FLinearColor(0.85f, 0.48f, 0.0f, 1.0f),
                    ESlateColorStylingMode::UseColor_Specified));
    Rows->AddChildToVerticalBox(ResourcesSection)->SetPadding(FMargin(8.0f, 10.0f, 8.0f, 3.0f));
    PlayerResourcesLabel->SetText(FText("Show Player Resources"));
    PlayerResourcesLabel->SetAutoWrapText(true);
    PlayerResourcesLabel->SetColorAndOpacity(
        FSlateColor(FLinearColor(0.62f, 0.62f, 0.62f, 1.0f),
                    ESlateColorStylingMode::UseColor_Specified));
    UHorizontalBoxSlot* PlayerResourcesLabelSlot =
        PlayerResourcesRow->AddChildToHorizontalBox(PlayerResourcesLabel);
    PlayerResourcesLabelSlot->SetSize(FSlateChildSize(0.55f, ESlateSizeRule::Fill));
    PlayerResourcesLabelSlot->SetPadding(FMargin(8.0f, 4.0f, 8.0f, 4.0f));
    PlayerResourcesLabelSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Center);
    UHorizontalBoxSlot* PlayerResourcesControlSlot =
        PlayerResourcesRow->AddChildToHorizontalBox(PlayerResources);
    PlayerResourcesControlSlot->SetSize(FSlateChildSize(0.45f, ESlateSizeRule::Fill));
    PlayerResourcesControlSlot->SetPadding(FMargin(8.0f, 4.0f, 8.0f, 4.0f));
    PlayerResourcesControlSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Center);
    Rows->AddChildToVerticalBox(PlayerResourcesRow)->SetPadding(FMargin(0.0f, 1.0f, 0.0f, 1.0f));
    PlayerResources->OnCheckStateChanged.Add(this, &HudRemoverSettingsPage::PlayerResourcesChanged);

    DynamicResourcesLabel->SetText(FText("Dynamic Resource Inventory"));
    DynamicResourcesLabel->SetAutoWrapText(true);
    DynamicResourcesLabel->SetColorAndOpacity(
        FSlateColor(FLinearColor(0.62f, 0.62f, 0.62f, 1.0f),
                    ESlateColorStylingMode::UseColor_Specified));
    UHorizontalBoxSlot* DynamicResourcesLabelSlot =
        DynamicResourcesRow->AddChildToHorizontalBox(DynamicResourcesLabel);
    DynamicResourcesLabelSlot->SetSize(FSlateChildSize(0.55f, ESlateSizeRule::Fill));
    DynamicResourcesLabelSlot->SetPadding(FMargin(8.0f, 4.0f, 8.0f, 4.0f));
    DynamicResourcesLabelSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Center);
    UHorizontalBoxSlot* DynamicResourcesControlSlot =
        DynamicResourcesRow->AddChildToHorizontalBox(DynamicResources);
    DynamicResourcesControlSlot->SetSize(FSlateChildSize(0.45f, ESlateSizeRule::Fill));
    DynamicResourcesControlSlot->SetPadding(FMargin(8.0f, 4.0f, 8.0f, 4.0f));
    DynamicResourcesControlSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Center);
    Rows->AddChildToVerticalBox(DynamicResourcesRow)->SetPadding(FMargin(0.0f, 1.0f, 0.0f, 1.0f));
    DynamicResources->OnCheckStateChanged.Add(this, &HudRemoverSettingsPage::DynamicResourcesChanged);

    ResourceVisibleSecondsLabel->SetText(FText("Keep Resources Visible (Seconds)"));
    ResourceVisibleSecondsLabel->SetAutoWrapText(true);
    ResourceVisibleSecondsLabel->SetColorAndOpacity(
        FSlateColor(FLinearColor(0.62f, 0.62f, 0.62f, 1.0f),
                    ESlateColorStylingMode::UseColor_Specified));
    UHorizontalBoxSlot* ResourceVisibleSecondsLabelSlot =
        ResourceVisibleSecondsRow->AddChildToHorizontalBox(ResourceVisibleSecondsLabel);
    ResourceVisibleSecondsLabelSlot->SetSize(FSlateChildSize(0.55f, ESlateSizeRule::Fill));
    ResourceVisibleSecondsLabelSlot->SetPadding(FMargin(8.0f, 4.0f, 8.0f, 4.0f));
    ResourceVisibleSecondsLabelSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Center);
    UHorizontalBoxSlot* ResourceVisibleSecondsControlSlot =
        ResourceVisibleSecondsRow->AddChildToHorizontalBox(ResourceVisibleSeconds);
    ResourceVisibleSecondsControlSlot->SetSize(FSlateChildSize(0.45f, ESlateSizeRule::Fill));
    ResourceVisibleSecondsControlSlot->SetPadding(FMargin(8.0f, 4.0f, 8.0f, 4.0f));
    ResourceVisibleSecondsControlSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Center);
    Rows->AddChildToVerticalBox(ResourceVisibleSecondsRow)->SetPadding(FMargin(0.0f, 1.0f, 0.0f, 1.0f));
    ResourceVisibleSeconds->SetMinValue(0.5f);
    ResourceVisibleSeconds->SetMaxValue(60.0f);
    ResourceVisibleSeconds->SetMinFractionalDigits(1);
    ResourceVisibleSeconds->SetMaxFractionalDigits(1);
    ResourceVisibleSeconds->SetValue(3.0f);
    ResourceVisibleSeconds->SetForegroundColor(
        FSlateColor(FLinearColor(0.85f, 0.48f, 0.0f, 1.0f),
                    ESlateColorStylingMode::UseColor_Specified));
    ResourceVisibleSeconds->OnValueChanged.Add(
        this, &HudRemoverSettingsPage::ResourceVisibleSecondsChanged);
  }

  void SetMod(HudRemover* InMod) { Mod = InMod; }

  void BeginHubPage(const TScriptInterface<IHubContext>& HubContext) {
    if (!Mod) {
      if (HubContext.GetObject())
        HubContext->WriteLog("(UI) HUD Remover", "Settings page opened without its mod actor.");
      return;
    }
    RefreshControls();
  }

  void HubPageOpened() { RefreshControls(); }
  void HubPageClosed() {}
  void GetContainerMode(bool& bStretchToContainer) { bStretchToContainer = true; }
  void GetPageInfo(FText& PageName) { PageName = FText("(UI) HUD Remover"); }

  void AutoHideChanged(bool Value);
  void IdleDelayChanged(float Value);
  void MutatorChanged(bool Value);
  void ObjectivesChanged(bool Value);
  void DynamicObjectivesChanged(bool Value);
  void ObjectiveVisibleSecondsChanged(float Value);
  void CompassChanged(bool Value);
  void OxygenThresholdChanged(float Value);
  void PlayerIconChanged(bool Value);
  void KeepPlayerVitalsChanged(bool Value);
  void ShowAmmoCountChanged(bool Value);
  void KeepAmmoAndSpecialCountChanged(bool Value);
  void OtherPlayersChanged(bool Value);
  void SpaceRigTopRightChanged(bool Value);
  void SpaceRigTopLeftChanged(bool Value);
  void PlayerResourcesChanged(bool Value);
  void DynamicResourcesChanged(bool Value);
  void ResourceVisibleSecondsChanged(float Value);
  void LaserPointerHudChanged(bool Value);

private:
  void RefreshControls();
};

class HudRemover : public AActor, public IHubMod {
  HudRemoverSettings* Settings = nullptr;
  UHUD_Main* MainHud = nullptr;
  UHUD_SpaceRig* SpaceRigHud = nullptr;
  UHUD_CrosshairManager* CrosshairManager = nullptr;
  UWidget* CrosshairWidget = nullptr;
  HudRemoverSettingsPage* SettingsPage = nullptr;
  UWidget* OxygenWidget = nullptr;
  TScriptInterface<IHub> ModHub;
  TMap<UWidget*, ESlateVisibility> HiddenWidgetVisibilities;
  TMap<UHUD_Resources_Player_Icon*, float> LastResourceAmounts;
  TArray<UObjectiveWidget*> TrackedObjectiveWidgets;
  TArray<UOptionalObjectiveWidget*> TrackedOptionalObjectiveWidgets;
  ESlateVisibility CrosshairOriginalVisibility = ESlateVisibility::Visible;
  ESlateVisibility OxygenOriginalVisibility = ESlateVisibility::Visible;
  float IdleFor = 0.0f;
  float ResourceVisibilityRemaining = 0.0f;
  float ObjectiveVisibilityRemaining = 0.0f;
  bool SettingsLoadAttempted = false;
  bool CrosshairHiddenByMod = false;
  bool ResourceSnapshotInitialized = false;
  bool OxygenVisibilityCaptured = false;

public:
  void ReceiveBeginPlay() { LoadSettings(); }

  void ReceiveTick(float DeltaSeconds) {
    if (!SettingsLoadAttempted) LoadSettings();
    if (!Settings) return;

    APlayerController* PlayerController = UGameplayStatics::GetPlayerController(this, 0);
    if (!PlayerController) return;

    AFSDHUD* GameHud = AFSDHUD::GetFSDHUD(PlayerController);
    ABP_HUD_SpaceRig* SpaceRigGameHud = GameHud ? Cast<ABP_HUD_SpaceRig>(GameHud) : nullptr;
    UHUD_SpaceRig* CurrentSpaceRigHud = SpaceRigGameHud ? SpaceRigGameHud->HUD : nullptr;
    UHUD_Main* CurrentHud = GameHud && !CurrentSpaceRigHud
                                ? Cast<UHUD_Main>(GameHud->GetHUDWidget())
                                : nullptr;
    UHUD_CrosshairManager* CurrentCrosshairManager =
        CurrentHud ? CurrentHud->HUD_CrosshairManager : nullptr;
    UWidget* CurrentCrosshair = CurrentHud
                                    ? static_cast<UWidget*>(
                                          CurrentCrosshairManager
                                              ? CurrentCrosshairManager->CrosshairSwitcher
                                              : nullptr)
                                    : CurrentSpaceRigHud
                                          ? static_cast<UWidget*>(CurrentSpaceRigHud->HUD_CrossHair_BasicDot_C_0)
                                          : nullptr;
    if (CurrentHud != MainHud || CurrentSpaceRigHud != SpaceRigHud ||
        CurrentCrosshairManager != CrosshairManager ||
        CurrentCrosshair != CrosshairWidget) {
      RestoreTrackedWidgets();
      RestoreObjectiveListeners();
      RestoreCrosshair();
      RestoreOxygenWidget();
      MainHud = CurrentHud;
      SpaceRigHud = CurrentSpaceRigHud;
      CrosshairManager = CurrentCrosshairManager;
      CrosshairWidget = CurrentCrosshair;
      IdleFor = 0.0f;
      ResourceVisibilityRemaining = 0.0f;
      ObjectiveVisibilityRemaining = 0.0f;
      ResourceSnapshotInitialized = false;
      LastResourceAmounts.Clear();
      if (MainHud) MainHud->RefreshHUDElements();
    }
    if (!CrosshairWidget && !MainHud && !SpaceRigHud) return;

    if (HasGameplayInput(PlayerController) ||
        ShouldKeepCrosshairVisible(PlayerController))
      IdleFor = 0.0f;
    else IdleFor += DeltaSeconds;

    TrackObjectiveUpdates();
    UpdateObjectiveVisibility(DeltaSeconds);
    ApplyCrosshairVisibility(PlayerController);
    UpdatePlayerResourceVisibility(DeltaSeconds);
    ApplyPersistentHudVisibility();
  }

  void ModRegistered(TScriptInterface<IHub> Hub) { ModHub = Hub; }
  void ModHubOpened() {}
  void ModHubClosed() {}
  void MaxPlayersChanged(int32 LobbySize) {}
  void KeybindingChanged(FName ActionName, FInputChord NewKey) {}
  void OnHubContext(const TScriptInterface<IHubContext>& HubContext) {}
  void GetDataSource(TScriptInterface<IHubDataSource>& DataSource) { DataSource = nullptr; }

  void GetModInfo(FText& ModName, FText& ModAuthor, FText& ModVersion) {
    ModName = FText("(UI) HUD Remover");
    ModAuthor = FText("NoSlopAllowed");
    ModVersion = FText("0.1.17");
  }

  void GetModPages(TArray<TScriptInterface<IHubPageWidget>>& HubPages) {
    HubPages.Clear();
    LoadSettings();
    if (!Settings) {
      Report("Could not load or create the settings save; the Mod Hub page was not registered.");
      return;
    }

    if (!SettingsPage) {
      APlayerController* PlayerController = UGameplayStatics::GetPlayerController(this, 0);
      HudRemoverSettingsPage* Page = Cast<HudRemoverSettingsPage>(
          UWidgetBlueprintLibrary::Create(this, StaticClassOf<HudRemoverSettingsPage>(), PlayerController));
      if (!Page) {
        Report("Could not create the Mod Hub settings page.");
        return;
      }
      Page->SetMod(this);
      SettingsPage = Page;
    }
    HubPages.Add(SettingsPage);
  }

  void SetAutoHideCrosshair(bool Value) {
    if (!Settings) {
      Report("The crosshair setting change was ignored because the settings save is unavailable.");
      return;
    }
    Settings->AutoHideCrosshair = Value;
    SaveSettings();
    ApplyCrosshairVisibility();
  }

  void SetIdleDelay(float Value) {
    if (!Settings) {
      Report("The crosshair delay change was ignored because the settings save is unavailable.");
      return;
    }
    Settings->CrosshairIdleDelay = UKismetMathLibrary::FClamp(Value, 0.5f, 60.0f);
    SaveSettings();
    ApplyCrosshairVisibility();
  }

  void SetShowMutatorIcon(bool Value) {
    if (!Settings) {
      Report("The mutator icon setting change was ignored because the settings save is unavailable.");
      return;
    }
    Settings->ShowMutatorIcon = Value;
    SaveSettings();
    ApplyPersistentHudVisibility();
  }

  void SetShowPlayerIcon(bool Value) {
    if (!Settings) {
      Report("The player icon setting change was ignored because the settings save is unavailable.");
      return;
    }
    Settings->ShowPlayerIcon = Value;
    SaveSettings();
    ApplyPersistentHudVisibility();
  }

  void SetKeepPlayerVitalsWhenIconHidden(bool Value) {
    if (!Settings) {
      Report("The player health, shield and perks setting change was ignored because the settings save is unavailable.");
      return;
    }
    Settings->KeepPlayerVitalsWhenIconHidden = Value;
    SaveSettings();
    ApplyPersistentHudVisibility();
  }

  void SetShowAmmoCount(bool Value) {
    if (!Settings) {
      Report("The ammo count setting change was ignored because the settings save is unavailable.");
      return;
    }
    Settings->ShowAmmoCount = Value;
    SaveSettings();
    ApplyPersistentHudVisibility();
  }

  void SetKeepAmmoAndSpecialCount(bool Value) {
    if (!Settings) {
      Report("The ammo and special count setting change was ignored because the settings save is unavailable.");
      return;
    }
    Settings->KeepAmmoAndSpecialCount = Value;
    SaveSettings();
    ApplyPersistentHudVisibility();
  }

  void SetShowOtherPlayerIcons(bool Value) {
    if (!Settings) {
      Report("The player icon setting change was ignored because the settings save is unavailable.");
      return;
    }
    Settings->ShowOtherPlayerIcons = Value;
    SaveSettings();
    ApplyPersistentHudVisibility();
  }

  void SetShowMainAndSecondaryObjectives(bool Value) {
    if (!Settings) {
      Report("The objectives setting change was ignored because the settings save is unavailable.");
      return;
    }
    Settings->ShowMainAndSecondaryObjectives = Value;
    if (!Value) {
      ObjectiveVisibilityRemaining = 0.0f;
      RestoreObjectiveListeners();
    }
    SaveSettings();
    ApplyPersistentHudVisibility();
  }

  void SetDynamicObjectives(bool Value) {
    if (!Settings) {
      Report("The dynamic objectives setting change was ignored because the settings save is unavailable.");
      return;
    }
    Settings->DynamicObjectives = Value;
    ObjectiveVisibilityRemaining = 0.0f;
    if (!Value) RestoreObjectiveListeners();
    SaveSettings();
    ApplyPersistentHudVisibility();
  }

  void SetObjectiveVisibleSeconds(float Value) {
    if (!Settings) {
      Report("The objective display delay change was ignored because the settings save is unavailable.");
      return;
    }
    Settings->ObjectiveVisibleSeconds = UKismetMathLibrary::FClamp(Value, 0.5f, 60.0f);
    SaveSettings();
  }

  void SetShowCompass(bool Value) {
    if (!Settings) {
      Report("The compass setting change was ignored because the settings save is unavailable.");
      return;
    }
    Settings->ShowCompass = Value;
    SaveSettings();
    ApplyPersistentHudVisibility();
  }

  void SetOxygenThreshold(float Value) {
    if (!Settings) {
      Report("The oxygen threshold change was ignored because the settings save is unavailable.");
      return;
    }
    Settings->OxygenShowThresholdPercent = UKismetMathLibrary::FClamp(Value, 0.0f, 100.0f);
    SaveSettings();
    ApplyPersistentHudVisibility();
  }

  void SetShowSpaceRigTopRight(bool Value) {
    if (!Settings) {
      Report("The Space Rig top-right setting change was ignored because the settings save is unavailable.");
      return;
    }
    Settings->ShowSpaceRigTopRight = Value;
    SaveSettings();
    ApplyPersistentHudVisibility();
  }

  void SetShowSpaceRigTopLeft(bool Value) {
    if (!Settings) {
      Report("The Space Rig top-left setting change was ignored because the settings save is unavailable.");
      return;
    }
    Settings->ShowSpaceRigTopLeft = Value;
    SaveSettings();
    ApplyPersistentHudVisibility();
  }

  void SetShowPlayerResources(bool Value) {
    if (!Settings) {
      Report("The player resources setting change was ignored because the settings save is unavailable.");
      return;
    }
    Settings->ShowPlayerResources = Value;
    SaveSettings();
    UpdatePlayerResourceVisibility(0.0f);
  }

  void SetDynamicPlayerResources(bool Value) {
    if (!Settings) {
      Report("The dynamic resources setting change was ignored because the settings save is unavailable.");
      return;
    }
    Settings->DynamicPlayerResources = Value;
    ResourceVisibilityRemaining = 0.0f;
    SaveSettings();
    UpdatePlayerResourceVisibility(0.0f);
  }

  void SetResourceVisibleSeconds(float Value) {
    if (!Settings) {
      Report("The resource display delay change was ignored because the settings save is unavailable.");
      return;
    }
    Settings->ResourceVisibleSeconds = UKismetMathLibrary::FClamp(Value, 0.5f, 60.0f);
    SaveSettings();
  }

  void SetShowHudWhenUsingLaserPointer(bool Value) {
    if (!Settings) {
      Report("The laser pointer HUD setting change was ignored because the settings save is unavailable.");
      return;
    }
    Settings->ShowHudWhenUsingLaserPointer = Value;
    SaveSettings();
    ApplyPersistentHudVisibility();
    UpdatePlayerResourceVisibility(0.0f);
  }

  void RefreshControls(HudRemoverSettingsPage* Page) {
    if (!Settings || !Page) return;
    Page->Initializing = true;
    Page->AutoHide->SetIsChecked(Settings->AutoHideCrosshair);
    Page->IdleDelay->SetValue(Settings->CrosshairIdleDelay);
    Page->Mutator->SetIsChecked(Settings->ShowMutatorIcon);
    Page->Objectives->SetIsChecked(Settings->ShowMainAndSecondaryObjectives);
    Page->DynamicObjectives->SetIsChecked(Settings->DynamicObjectives);
    Page->ObjectiveVisibleSeconds->SetValue(Settings->ObjectiveVisibleSeconds);
    Page->Compass->SetIsChecked(Settings->ShowCompass);
    Page->OxygenThreshold->SetValue(Settings->OxygenShowThresholdPercent);
    Page->PlayerIcon->SetIsChecked(Settings->ShowPlayerIcon);
    Page->KeepPlayerVitals->SetIsChecked(Settings->KeepPlayerVitalsWhenIconHidden);
    Page->ShowAmmoCount->SetIsChecked(Settings->ShowAmmoCount);
    Page->KeepAmmoAndSpecialCount->SetIsChecked(Settings->KeepAmmoAndSpecialCount);
    Page->OtherPlayers->SetIsChecked(Settings->ShowOtherPlayerIcons);
    Page->SpaceRigTopRight->SetIsChecked(Settings->ShowSpaceRigTopRight);
    Page->SpaceRigTopLeft->SetIsChecked(Settings->ShowSpaceRigTopLeft);
    Page->PlayerResources->SetIsChecked(Settings->ShowPlayerResources);
    Page->DynamicResources->SetIsChecked(Settings->DynamicPlayerResources);
    Page->ResourceVisibleSeconds->SetValue(Settings->ResourceVisibleSeconds);
    Page->LaserPointerHud->SetIsChecked(Settings->ShowHudWhenUsingLaserPointer);
    Page->Initializing = false;
  }

private:
  void SetWidgetEnabled(UWidget* Widget, bool Enabled) {
    if (!Widget) return;

    if (!Enabled) {
      ESlateVisibility OriginalVisibility = ESlateVisibility::Visible;
      if (!HiddenWidgetVisibilities.Find(Widget, OriginalVisibility))
        HiddenWidgetVisibilities.Add(Widget, Widget->GetVisibility());
      if (Widget->GetVisibility() != ESlateVisibility::Collapsed)
        Widget->SetVisibility(ESlateVisibility::Collapsed);
      return;
    }

    ESlateVisibility OriginalVisibility = ESlateVisibility::Visible;
    if (HiddenWidgetVisibilities.Find(Widget, OriginalVisibility)) {
      Widget->SetVisibility(OriginalVisibility);
      HiddenWidgetVisibilities.Remove(Widget);
    }
  }

  void RestoreTrackedWidgets() {
    TArray<UWidget*> Widgets;
    HiddenWidgetVisibilities.Keys(Widgets);
    for (UWidget* Widget : Widgets) {
      ESlateVisibility OriginalVisibility = ESlateVisibility::Visible;
      if (Widget && HiddenWidgetVisibilities.Find(Widget, OriginalVisibility))
        Widget->SetVisibility(OriginalVisibility);
    }
    HiddenWidgetVisibilities.Clear();
  }

  void TrackObjectiveWidgetList(UVerticalBox* List) {
    if (!List) return;
    for (int32 Index = 0; Index < List->GetChildrenCount(); ++Index) {
      UObjectiveWidget* ObjectiveWidget = Cast<UObjectiveWidget>(List->GetChildAt(Index));
      if (!ObjectiveWidget || TrackedObjectiveWidgets.Contains(ObjectiveWidget)) continue;
      ObjectiveWidget->OnObjectiveWidgetUpdated.Add(
          this, &HudRemover::OnObjectiveWidgetUpdated);
      TrackedObjectiveWidgets.Add(ObjectiveWidget);
      ObjectiveVisibilityRemaining = Settings->ObjectiveVisibleSeconds;
    }
  }

  void TrackOptionalObjectiveWidgets(UVerticalBox* List) {
    if (!List) return;
    for (int32 Index = 0; Index < List->GetChildrenCount(); ++Index) {
      UOptionalObjectiveWidget* ObjectiveWidget =
          Cast<UOptionalObjectiveWidget>(List->GetChildAt(Index));
      if (!ObjectiveWidget ||
          TrackedOptionalObjectiveWidgets.Contains(ObjectiveWidget))
        continue;
      ObjectiveWidget->OnWidgetUpdated.Add(
          this, &HudRemover::OnOptionalObjectiveWidgetUpdated);
      TrackedOptionalObjectiveWidgets.Add(ObjectiveWidget);
      ObjectiveVisibilityRemaining = Settings->ObjectiveVisibleSeconds;
    }
  }

  void TrackObjectiveUpdates() {
    if (!MainHud || !MainHud->HUD_Objectives || !Settings ||
        !Settings->ShowMainAndSecondaryObjectives || !Settings->DynamicObjectives)
      return;
    TrackObjectiveWidgetList(MainHud->HUD_Objectives->VerticalBox_Primary);
    TrackObjectiveWidgetList(MainHud->HUD_Objectives->VerticalBox_Secondary);
    TrackOptionalObjectiveWidgets(MainHud->HUD_Objectives->VerticalBox_Optional);
  }

  void RestoreObjectiveListeners() {
    for (UObjectiveWidget* ObjectiveWidget : TrackedObjectiveWidgets) {
      if (ObjectiveWidget)
        ObjectiveWidget->OnObjectiveWidgetUpdated.Remove(
            this, &HudRemover::OnObjectiveWidgetUpdated);
    }
    for (UOptionalObjectiveWidget* ObjectiveWidget : TrackedOptionalObjectiveWidgets) {
      if (ObjectiveWidget)
        ObjectiveWidget->OnWidgetUpdated.Remove(
            this, &HudRemover::OnOptionalObjectiveWidgetUpdated);
    }
    TrackedObjectiveWidgets.Clear();
    TrackedOptionalObjectiveWidgets.Clear();
  }

  void OnObjectiveWidgetUpdated(UObjectiveWidget* ObjectiveWidget) {
    if (ObjectiveWidget && Settings && Settings->ShowMainAndSecondaryObjectives &&
        Settings->DynamicObjectives)
      ObjectiveVisibilityRemaining = Settings->ObjectiveVisibleSeconds;
  }

  void OnOptionalObjectiveWidgetUpdated(UOptionalObjectiveWidget* ObjectiveWidget) {
    if (ObjectiveWidget && Settings && Settings->ShowMainAndSecondaryObjectives &&
        Settings->DynamicObjectives)
      ObjectiveVisibilityRemaining = Settings->ObjectiveVisibleSeconds;
  }

  void UpdateObjectiveVisibility(float DeltaSeconds) {
    if (!Settings || !Settings->ShowMainAndSecondaryObjectives ||
        !Settings->DynamicObjectives) {
      ObjectiveVisibilityRemaining = 0.0f;
    } else if (ObjectiveVisibilityRemaining > DeltaSeconds) {
      ObjectiveVisibilityRemaining -= DeltaSeconds;
    } else {
      ObjectiveVisibilityRemaining = 0.0f;
    }
  }

  void ApplyPersistentHudVisibility() {
    if (!Settings) return;
    const bool ForceShowHud = ShouldForceShowHudForLaserPointer();
    if (MainHud) {
      ApplyPlayerInfoVisibility(ForceShowHud);
      SetWidgetEnabled(MainHud->HUD_TeamDisplay_Small,
                       ForceShowHud || Settings->ShowOtherPlayerIcons);
      SetWidgetEnabled(MainHud->HUD_MutatorsAndWarnings_3,
                       ForceShowHud || Settings->ShowMutatorIcon);
      UHUD_ObjectivesBox* Objectives = MainHud->HUD_Objectives;
      if (Objectives) {
        const bool ShowObjectivePanel =
            ForceShowHud ||
            (Settings->ShowMainAndSecondaryObjectives &&
             (!Settings->DynamicObjectives || ObjectiveVisibilityRemaining > 0.0f));
        SetWidgetEnabled(Objectives, ShowObjectivePanel);
      }
      if (MainHud->HUD_Radar2)
        SetWidgetEnabled(MainHud->HUD_Radar2->CompassImage,
                         ForceShowHud || Settings->ShowCompass);
      SetWidgetEnabled(MainHud->BS_Altimeter_505, ForceShowHud || Settings->ShowCompass);
      SetWidgetEnabled(MainHud->HUD_Seed_1, ForceShowHud || Settings->ShowCompass);
      ApplyBottomRightHudVisibility(ForceShowHud);
    } else {
      RestoreOxygenWidget();
    }
    ApplyOxygenVisibility(ForceShowHud);
    if (SpaceRigHud && SpaceRigHud->Screen_CharacterInfo) {
      SetWidgetEnabled(SpaceRigHud->Screen_CharacterInfo->CharSelect_Rank,
                       ForceShowHud || Settings->ShowSpaceRigTopRight);
      SetWidgetEnabled(SpaceRigHud->Screen_CharacterInfo->UI_TeamDisplay,
                       ForceShowHud || Settings->ShowSpaceRigTopLeft);
    }
  }

  void ApplyPlayerInfoVisibility(bool ForceShowHud) {
    UHUD_PlayerInfo* PlayerInfo = MainHud ? MainHud->HUD_PlayerInfo : nullptr;
    if (!PlayerInfo) return;

    const bool ShowPlayerIcon = ForceShowHud || Settings->ShowPlayerIcon;
    const bool ShowPlayerVitals =
        ShowPlayerIcon || Settings->KeepPlayerVitalsWhenIconHidden;
    SetWidgetEnabled(PlayerInfo, ShowPlayerIcon || ShowPlayerVitals);
    if (ShowPlayerIcon || ShowPlayerVitals)
      PlayerInfo->SetElementVisibility(ShowPlayerIcon, ShowPlayerVitals);
    SetWidgetEnabled(PlayerInfo->HUD_PlayerPerks, ShowPlayerVitals);
  }

  void ApplyBottomRightHudVisibility(bool ForceShowHud) {
    const bool ShowAmmoCount = ForceShowHud || Settings->ShowAmmoCount;
    const bool KeepCounts =
        ForceShowHud || Settings->ShowAmmoCount || Settings->KeepAmmoAndSpecialCount;
    SetWidgetEnabled(MainHud->Retainer_BottomRight, KeepCounts);
    SetWidgetEnabled(MainHud->BS_Grenades_239, KeepCounts);
    SetWidgetEnabled(MainHud->BS_Flares_330, ShowAmmoCount);
    SetWidgetEnabled(MainHud->HUD_Flashlight_C_0, ShowAmmoCount);
  }

  void RestoreOxygenWidget() {
    if (OxygenVisibilityCaptured && OxygenWidget)
      OxygenWidget->SetVisibility(OxygenOriginalVisibility);
    OxygenWidget = nullptr;
    OxygenVisibilityCaptured = false;
  }

  void ApplyOxygenVisibility(bool ForceShowHud) {
    UHUD_Oxygen* OxygenHud = MainHud ? MainHud->HUD_Oxygen : nullptr;
    if (!OxygenHud || !OxygenHud->Oxygenbar) {
      RestoreOxygenWidget();
      return;
    }

    if (OxygenWidget != OxygenHud) {
      RestoreOxygenWidget();
      OxygenWidget = OxygenHud;
      OxygenOriginalVisibility = OxygenHud->GetVisibility();
      OxygenVisibilityCaptured = true;
    }

    const bool OxygenIsLow =
        OxygenHud->Oxygenbar->Percent * 100.0f < Settings->OxygenShowThresholdPercent;
    OxygenHud->SetVisibility(ForceShowHud || OxygenIsLow ? ESlateVisibility::Visible
                                                         : ESlateVisibility::Collapsed);
  }

  void UpdatePlayerResourceVisibility(float DeltaSeconds) {
    if (!MainHud || !Settings || !MainHud->HUD_Resources_Player) return;

    UHUD_Resources_Player* ResourcesHud = MainHud->HUD_Resources_Player;
    bool ResourceCountChanged = false;
    if (ResourcesHud->ResourceParent) {
      TArray<UHUD_Resources_Player_Icon*> CurrentIcons;
      TArray<float> CurrentAmounts;
      for (int32 Index = 0; Index < ResourcesHud->ResourceParent->GetChildrenCount(); ++Index) {
        UHUD_Resources_Player_Icon* Icon =
            Cast<UHUD_Resources_Player_Icon>(ResourcesHud->ResourceParent->GetChildAt(Index));
        if (!Icon) continue;

        float PreviousAmount = 0.0f;
        if (LastResourceAmounts.Find(Icon, PreviousAmount)) {
          if (PreviousAmount != Icon->amount) ResourceCountChanged = true;
        } else if (ResourceSnapshotInitialized) {
          ResourceCountChanged = true;
        }
        CurrentIcons.Add(Icon);
        CurrentAmounts.Add(Icon->amount);
      }

      if (ResourceSnapshotInitialized && CurrentIcons.Num() != LastResourceAmounts.Num())
        ResourceCountChanged = true;

      LastResourceAmounts.Clear();
      for (int32 Index = 0; Index < CurrentIcons.Num(); ++Index)
        LastResourceAmounts.Add(CurrentIcons[Index], CurrentAmounts[Index]);
      ResourceSnapshotInitialized = true;
    }

    if (Settings->ShowPlayerResources && Settings->DynamicPlayerResources) {
      if (ResourceCountChanged) {
        ResourceVisibilityRemaining = Settings->ResourceVisibleSeconds;
      } else if (ResourceVisibilityRemaining > DeltaSeconds) {
        ResourceVisibilityRemaining -= DeltaSeconds;
      } else {
        ResourceVisibilityRemaining = 0.0f;
      }
    } else {
      ResourceVisibilityRemaining = 0.0f;
    }

    const bool ShowResources =
        ShouldForceShowHudForLaserPointer() ||
        (Settings->ShowPlayerResources &&
         (!Settings->DynamicPlayerResources || ResourceVisibilityRemaining > 0.0f));
    SetWidgetEnabled(ResourcesHud, ShowResources);
  }

  bool HasGameplayInput(APlayerController* PlayerController) const {
    const float Threshold = 0.1f;
    float MouseDeltaX = 0.0f;
    float MouseDeltaY = 0.0f;
    PlayerController->GetInputMouseDelta(MouseDeltaX, MouseDeltaY);
    if (MouseDeltaX != 0.0f || MouseDeltaY != 0.0f)
      return true;

    return UKismetMathLibrary::Abs(PlayerController->GetInputAxisValue("MoveForward")) > Threshold ||
           UKismetMathLibrary::Abs(PlayerController->GetInputAxisValue("MoveRight")) > Threshold ||
           UKismetMathLibrary::Abs(PlayerController->GetInputAxisValue("MoveUp")) > Threshold ||
           UKismetMathLibrary::Abs(PlayerController->GetInputAxisValue("MoveForwardRate")) > Threshold ||
           UKismetMathLibrary::Abs(PlayerController->GetInputAxisValue("MoveRightRate")) > Threshold ||
           UKismetMathLibrary::Abs(PlayerController->GetInputAxisValue("MoveUpRate")) > Threshold ||
           UKismetMathLibrary::Abs(PlayerController->GetInputAxisValue("Turn")) > Threshold ||
           UKismetMathLibrary::Abs(PlayerController->GetInputAxisValue("LookUp")) > Threshold ||
           UKismetMathLibrary::Abs(PlayerController->GetInputAxisValue("TurnRate")) > Threshold ||
           UKismetMathLibrary::Abs(PlayerController->GetInputAxisValue("LookUpRate")) > Threshold ||
           UKismetMathLibrary::Abs(PlayerController->GetInputAxisValue("Roll")) > Threshold ||
           UKismetMathLibrary::Abs(PlayerController->GetInputAxisValue("MouseWheelAxis")) > Threshold ||
           IsKeyActive(PlayerController, FKey{FName("LeftControl")}) ||
           IsKeyActive(PlayerController, FKey{FName("RightControl")}) ||
           IsKeyActive(PlayerController, FKey{FName("LeftMouseButton")}) ||
           IsKeyActive(PlayerController, FKey{FName("RightMouseButton")}) ||
           IsKeyActive(PlayerController, FKey{FName("MiddleMouseButton")}) ||
           IsKeyActive(PlayerController, FKey{FName("SpaceBar")}) ||
           IsKeyActive(PlayerController, FKey{FName("E")}) ||
           IsKeyActive(PlayerController, FKey{FName("F")}) ||
           IsKeyActive(PlayerController, FKey{FName("G")}) ||
           IsKeyActive(PlayerController, FKey{FName("Q")}) ||
           IsKeyActive(PlayerController, FKey{FName("R")}) ||
           IsKeyActive(PlayerController, FKey{FName("V")}) ||
           IsKeyActive(PlayerController, FKey{FName("X")}) ||
           IsKeyActive(PlayerController, FKey{FName("C")}) ||
           IsKeyActive(PlayerController, FKey{FName("Z")}) ||
           IsKeyActive(PlayerController, FKey{FName("Tab")}) ||
           IsKeyActive(PlayerController, FKey{FName("LeftShift")}) ||
           IsKeyActive(PlayerController, FKey{FName("One")}) ||
           IsKeyActive(PlayerController, FKey{FName("Two")}) ||
           IsKeyActive(PlayerController, FKey{FName("Three")}) ||
           IsKeyActive(PlayerController, FKey{FName("Four")}) ||
           IsKeyActive(PlayerController, FKey{FName("Five")});
  }

  bool IsKeyActive(APlayerController* PlayerController, FKey Key) const {
    return PlayerController->IsInputKeyDown(Key) ||
           PlayerController->WasInputKeyJustPressed(Key);
  }

  void RestoreCrosshair() {
    if (CrosshairHiddenByMod && CrosshairWidget)
      CrosshairWidget->SetVisibility(CrosshairOriginalVisibility);
    CrosshairHiddenByMod = false;
  }

  bool IsLaserPointerActive() const {
    return MainHud &&
           ((MainHud->HUD_PlayerInfo && MainHud->HUD_PlayerInfo->UsingLaserpointer) ||
            (MainHud->BS_Grenades_239 && MainHud->BS_Grenades_239->LaserpointerPressed) ||
            (MainHud->BS_Flares_330 && MainHud->BS_Flares_330->LaserpointerPressed));
  }

  bool ShouldForceShowHudForLaserPointer() const {
    return Settings && Settings->ShowHudWhenUsingLaserPointer && IsLaserPointerActive();
  }

  bool ShouldKeepCrosshairVisible(APlayerController* PlayerController) const {
    if (!PlayerController) return false;
    if (IsLaserPointerActive()) return true;

    APlayerCharacter* Character = Cast<APlayerCharacter>(PlayerController->K2_GetPawn());
    if (!Character) return false;
    if (Character->IsRunning) return true;

    UCharacterMovementComponent* Movement = Character->CharacterMovement;
    return Movement &&
           (Movement->MovementMode == EMovementMode::MOVE_Falling ||
            Movement->MovementMode == EMovementMode::MOVE_Flying);
  }

  void ApplyCrosshairVisibility(APlayerController* PlayerController = nullptr) {
    if (!CrosshairWidget || !Settings) return;
    if (!PlayerController) PlayerController = UGameplayStatics::GetPlayerController(this, 0);

    const bool ShouldHide = Settings->AutoHideCrosshair &&
                            IdleFor >= Settings->CrosshairIdleDelay &&
                            !ShouldKeepCrosshairVisible(PlayerController);
    UWidget* Crosshair = CrosshairWidget;
    if (ShouldHide) {
      if (!CrosshairHiddenByMod) {
        CrosshairOriginalVisibility = Crosshair->GetVisibility();
        CrosshairHiddenByMod = true;
      }
      if (Crosshair->GetVisibility() != ESlateVisibility::Collapsed)
        Crosshair->SetVisibility(ESlateVisibility::Collapsed);
    } else {
      RestoreCrosshair();
    }
  }

  void LoadSettings() {
    if (SettingsLoadAttempted) return;
    SettingsLoadAttempted = true;

    if (UGameplayStatics::DoesSaveGameExist("OLEDHUDRemover_Settings", 0)) {
      USaveGame* SavedObject =
          UGameplayStatics::LoadGameFromSlot("OLEDHUDRemover_Settings", 0);
      Settings = Cast<HudRemoverSettings>(SavedObject);
      if (!Settings) Report("The saved settings were unreadable; defaults will be restored.");
    }

    if (!Settings) {
      Settings = Cast<HudRemoverSettings>(
          UGameplayStatics::CreateSaveGameObject(HudRemoverSettings::StaticClass()));
      if (!Settings) {
        Report("Could not create the settings save.");
        return;
      }
    }

    bool SettingsChanged = false;
    if (!Settings->CrosshairIdleDelayDefaultMigrated) {
      Settings->CrosshairIdleDelay = 5.0f;
      Settings->CrosshairIdleDelayDefaultMigrated = true;
      SettingsChanged = true;
    }
    if (!Settings->ShowHudWhenUsingLaserPointerDefaultMigrated) {
      Settings->ShowHudWhenUsingLaserPointer = true;
      Settings->ShowHudWhenUsingLaserPointerDefaultMigrated = true;
      SettingsChanged = true;
    }
    if (Settings->CrosshairIdleDelay < 0.5f ||
        Settings->CrosshairIdleDelay > 60.0f) {
      Settings->CrosshairIdleDelay = 5.0f;
      SettingsChanged = true;
    }
    if (Settings->ResourceVisibleSeconds < 0.5f ||
        Settings->ResourceVisibleSeconds > 60.0f) {
      Settings->ResourceVisibleSeconds = 3.0f;
      SettingsChanged = true;
    }
    if (Settings->ObjectiveVisibleSeconds < 0.5f ||
        Settings->ObjectiveVisibleSeconds > 60.0f) {
      Settings->ObjectiveVisibleSeconds = 3.0f;
      SettingsChanged = true;
    }
    if (Settings->OxygenShowThresholdPercent < 0.0f ||
        Settings->OxygenShowThresholdPercent > 100.0f) {
      Settings->OxygenShowThresholdPercent = 50.0f;
      SettingsChanged = true;
    }
    if (SettingsChanged) {
      SaveSettings();
    }
  }

  void SaveSettings() {
    if (!Settings) {
      Report("Settings were not saved because the settings object is unavailable.");
      return;
    }
    if (!UGameplayStatics::SaveGameToSlot(Settings, "OLEDHUDRemover_Settings", 0))
      Report("Could not write the settings save.");
  }

  void Report(FString Message) {
    if (ModHub.GetObject()) {
      ModHub->WriteLog("(UI) HUD Remover", Message);
      return;
    }
    AFSDGameState* GameState = UGameFunctionLibrary::GetFSDGameState(this);
    if (GameState) GameState->PostGameMessage(FString("(UI) HUD Remover: ") + Message);
  }
};

void HudRemoverSettingsPage::RefreshControls() {
  if (Mod) Mod->RefreshControls(this);
}

void HudRemoverSettingsPage::AutoHideChanged(bool Value) {
  if (!Initializing && Mod) Mod->SetAutoHideCrosshair(Value);
}

void HudRemoverSettingsPage::IdleDelayChanged(float Value) {
  if (!Initializing && Mod) Mod->SetIdleDelay(Value);
}

void HudRemoverSettingsPage::MutatorChanged(bool Value) {
  if (!Initializing && Mod) Mod->SetShowMutatorIcon(Value);
}

void HudRemoverSettingsPage::ObjectivesChanged(bool Value) {
  if (!Initializing && Mod) Mod->SetShowMainAndSecondaryObjectives(Value);
}

void HudRemoverSettingsPage::DynamicObjectivesChanged(bool Value) {
  if (!Initializing && Mod) Mod->SetDynamicObjectives(Value);
}

void HudRemoverSettingsPage::ObjectiveVisibleSecondsChanged(float Value) {
  if (!Initializing && Mod) Mod->SetObjectiveVisibleSeconds(Value);
}

void HudRemoverSettingsPage::CompassChanged(bool Value) {
  if (!Initializing && Mod) Mod->SetShowCompass(Value);
}

void HudRemoverSettingsPage::OxygenThresholdChanged(float Value) {
  if (!Initializing && Mod) Mod->SetOxygenThreshold(Value);
}

void HudRemoverSettingsPage::PlayerIconChanged(bool Value) {
  if (!Initializing && Mod) Mod->SetShowPlayerIcon(Value);
}

void HudRemoverSettingsPage::KeepPlayerVitalsChanged(bool Value) {
  if (!Initializing && Mod) Mod->SetKeepPlayerVitalsWhenIconHidden(Value);
}

void HudRemoverSettingsPage::ShowAmmoCountChanged(bool Value) {
  if (!Initializing && Mod) Mod->SetShowAmmoCount(Value);
}

void HudRemoverSettingsPage::KeepAmmoAndSpecialCountChanged(bool Value) {
  if (!Initializing && Mod) Mod->SetKeepAmmoAndSpecialCount(Value);
}

void HudRemoverSettingsPage::OtherPlayersChanged(bool Value) {
  if (!Initializing && Mod) Mod->SetShowOtherPlayerIcons(Value);
}

void HudRemoverSettingsPage::SpaceRigTopRightChanged(bool Value) {
  if (!Initializing && Mod) Mod->SetShowSpaceRigTopRight(Value);
}

void HudRemoverSettingsPage::SpaceRigTopLeftChanged(bool Value) {
  if (!Initializing && Mod) Mod->SetShowSpaceRigTopLeft(Value);
}

void HudRemoverSettingsPage::PlayerResourcesChanged(bool Value) {
  if (!Initializing && Mod) Mod->SetShowPlayerResources(Value);
}

void HudRemoverSettingsPage::DynamicResourcesChanged(bool Value) {
  if (!Initializing && Mod) Mod->SetDynamicPlayerResources(Value);
}

void HudRemoverSettingsPage::ResourceVisibleSecondsChanged(float Value) {
  if (!Initializing && Mod) Mod->SetResourceVisibleSeconds(Value);
}

void HudRemoverSettingsPage::LaserPointerHudChanged(bool Value) {
  if (!Initializing && Mod) Mod->SetShowHudWhenUsingLaserPointer(Value);
}

class InitCave : public HudRemover {};
class InitSpacerig : public HudRemover {};
