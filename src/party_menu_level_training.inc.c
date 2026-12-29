static bool32 CanOpenPartyLevelTraining(void)
{
    return !gMain.inBattle
        && gPartyMenu.menuType == PARTY_MENU_TYPE_FIELD
        && gPartyMenu.action == PARTY_ACTION_CHOOSE_MON
        && gPartyMenu.exitCallback == CB2_ReturnToFieldWithOpenMenu
        && !MenuHelpers_IsLinkActive()
        && !InMultiPartnerRoom()
        && !InBattleFactory()
        && !InSlateportBattleTent()
        && !InBattlePike()
        && CurrentBattlePyramidLocation() == PYRAMID_LOCATION_NONE;
}

static void Task_ConfirmPartyLevelTraining(u8 taskId)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];

    switch (Menu_ProcessInputNoWrapClearOnChoose())
    {
    case 0:
        BufferMonStatsToTaskData(mon, sPartyMenuInternal->data);
        sInitialLevel = GetMonData(mon, MON_DATA_LEVEL);
        if (!TryTrainPokemonLevel(mon))
        {
            sInitialLevel = 0;
            Task_ReturnToChooseMonAfterText(taskId);
            return;
        }

        sFinalLevel = GetMonData(mon, MON_DATA_LEVEL);
        sLevelTraining = TRUE;
        BufferMonStatsToTaskData(mon, &sPartyMenuInternal->data[NUM_STATS]);
        UpdateMonDisplayInfoAfterRareCandy(gPartyMenu.slotId, mon);
        PlayFanfareByFanfareNum(FANFARE_LEVEL_UP);
        GetMonNickname(mon, gStringVar1);
        ConvertIntToDecimalStringN(gStringVar2, sFinalLevel, STR_CONV_MODE_LEFT_ALIGN, 3);
        StringExpandPlaceholders(gStringVar4, gText_PkmnElevatedToLvVar2);
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        ScheduleBgCopyTilemapToVram(2);
        gTasks[taskId].func = Task_DisplayLevelUpStatsPg1;
        break;
    case 1:
    case MENU_B_PRESSED:
        Task_ReturnToChooseMonAfterText(taskId);
        break;
    }
}

static void Task_ShowPartyLevelTrainingConfirmation(u8 taskId)
{
    if (!IsPartyMenuTextPrinterActive())
    {
        PartyMenuDisplayYesNoMenu();
        gTasks[taskId].func = Task_ConfirmPartyLevelTraining;
    }
}

static void OpenPartyLevelTraining(u8 taskId)
{
    if (gPartyMenu.slotId < 0 || gPartyMenu.slotId >= gPlayerPartyCount)
        return;

    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    if (!CanEditPokemonTraining(mon))
    {
        PlaySE(SE_FAILURE);
        return;
    }

    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    if (GetRareCandyTargetExp(mon, 1) == 0)
    {
        static const u8 sText_LevelTrainingLimit[] = _("This Pokémon is at its\nlevel limit.{PAUSE_UNTIL_PRESS}");
        PlaySE(SE_FAILURE);
        DisplayPartyMenuMessage(sText_LevelTrainingLimit, TRUE);
        gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
    }
    else
    {
        PlaySE(SE_SELECT);
        GetMonNickname(mon, gStringVar1);
        ConvertIntToDecimalStringN(gStringVar2, GetMonData(mon, MON_DATA_LEVEL) + 1, STR_CONV_MODE_LEFT_ALIGN, 3);
        StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("Train {STR_VAR_1} to Lv. {STR_VAR_2}?"));
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        gTasks[taskId].func = Task_ShowPartyLevelTrainingConfirmation;
    }
    ScheduleBgCopyTilemapToVram(2);
}

static void CB2_ReturnToPartyMenuAfterLevelTraining(void)
{
    InitPartyMenu(PARTY_MENU_TYPE_FIELD, KEEP_PARTY_LAYOUT, PARTY_ACTION_CHOOSE_MON, TRUE,
                  PARTY_MSG_CHOOSE_MON, Task_HandleChooseMonInput, gPartyMenu.exitCallback);
}
