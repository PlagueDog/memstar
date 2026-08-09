function spMainGUI::onOpen::1()
{
	if(!isFile($consoleWorld::appendedSearchPath @ "/" @ $temp @ ".cs"))
	{
		%missingScript = $consoleWorld::appendedSearchPath @ "\\" @ $temp @ ".cs";
		%fileFail = true;
	}
	if(!isFile(String::Replace($consoleWorld::appendedSearchPath, "\\", "/") @ "/" @ $temp @ ".mis"))
	{
		%missingMap = $consoleWorld::appendedSearchPath @ "\\" @ $temp @ ".mis";
		%fileFail = true;
	}
	
	if(%fileFail)
	{
		IDFNT_FONTIS_12_4 = 00151063, "fontis12_6.pft";
		%temp = *IDSTR_PRIORITY_MESG;
		IDSTR_PRIORITY_MESG = 00130418, *IDSTR_NOVA_ERR_CAMPAIGN_MISSION;
		if($temp != "<INVALID TAG>")
		{
			localMessageBox(*IDSTR_NOVA_ERR_CAMPAIGN_MISSION_MISSING @ %missingScript @ "\n" @ %missingMap @ "\n" @ *IDSTR_NOVA_ERR_CAMPAIGN_MISSION_DISABLE);
		}
		else
		{
			localMessageBox(*IDSTR_NOVA_ERR_CAMPAIGN_MISSION_INVALID @ *IDSTR_NOVA_ERR_CAMPAIGN_MISSION_DISABLE);
		}
		IDFNT_FONTIS_12_4 = 00151063, "fontis12_4.pft";
		IDSTR_PRIORITY_MESG = 00130418, %temp;
		schedule("control::setActive(missionBriefButton, false);", 0);
		schedule("control::setActive(missionStartButton, false);", 0);
		schedule("control::setActive(missionSaveButton, false);", 0);
	}
}