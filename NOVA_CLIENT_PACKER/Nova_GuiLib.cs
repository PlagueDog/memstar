function Nova::getLastClientObject()
{
	while(getNextObject(0,%iter) != 0)
	{
		%iter = getNextObject(0,%iter);
	}
	return %iter;
}

function newGUIObject(%name, %class, %x, %y, %width, %height, %conVar, %conCmd, %opaque, %fillColorIndex, %highlightlColorIndex, %disableColorIndex, %border, %borderColorIndex, %borderSelectColorIndex, %borderDisableColorIndex)
{
    if(!strlen(%name) && !strlen(%class))
    {
        echo("newGUIObject(ObjectName, ClassName, [x], [y], [width], [height], [conVar], [conCmd], [isOpaque], [fillColorIndex], [highlightlColorIndex], [disableColorIndex], [hasBorder], [borderColorIndex], [borderDisableColorIndex]);");
        break;
    }
    else
    {
        newobject(%name, %class, %x, %y, _(%width,50), _(%height,50), _(%conVar,%null), _(%conCmd,%null));
		if(!isObject(%name))
		{
			return;
		}
		
		%object = Nova::getLastClientObject();
		
		if(strlen(%opaque))
		{
			setGuiObjectOpaque(%object,%opaque);
		}
				
		if(strlen(%fillColorIndex))
		{
			setGuiObjectFillColor(%object,%fillColorIndex);
		}
				
		if(strlen(%highlightlColorIndex))
		{
			setGuiObjectHighlightColor(%object,%highlightlColorIndex);
		}
				
		if(strlen(%disableColorIndex))
		{
			setGuiObjectDisableColor(%object,%disableColorIndex);
		}
				
		if(strlen(%border))
		{
			setGuiObjectBorder(%object,%border);
		}
				
		if(strlen(%borderColorIndex))
		{
			setGuiObjectBorderColor(%object,%borderColorIndex);
		}
				
		if(strlen(%borderSelectColorIndex))
		{
			setGuiObjectBorderSelectColor(%object,%borderSelectColorIndex);
		}
				
		if(strlen(%borderDisableColorIndex))
		{
			setGuiObjectBorderDisableColor(%object,%borderDisableColorIndex);
		}
        addToSet($currentGUI, %name);
    }
}

function getGuiObjectID(%id)
{
	while(isObject("dummyGuiObject"))
	{
		deleteObject("dummyGuiObject");
	}
	
	if(!isNumeric(%id))
	{
		newObject(dummyGuiObject, Simgui::control, 0, 0, 0, 0);
		addToSet(%id,dummyGuiObject);
		%guiObjectID = getGroup(%id @ "\\dummyGuiObject");
		deleteObject(%id @ "\\dummyGuiObject");
		return %guiObjectID;
	}
	return %guiObject;
}

function Nova::getGuiObjectPosition(%id)
{
	if(!isObject(%id))
	{
		echo("Nova::getGuiObjectPosition: Object ", %id, " not found.");
		return 0;
	}

	if(!isNumeric(%id))
	{
		%guiObject = getGuiObjectID(%id);
		return getGuiObjectPosition(%guiObject);
	}
	return getGuiObjectPosition(%id);
}

function Nova::getGuiObjectExtent(%id)
{
	if(!isObject(%id))
	{
		echo("Nova::getGuiObjectPosition: Object ", %id, " not found.");
		return 0;
	}
	
	if(!isNumeric(%id))
	{
		%guiObject = getGuiObjectID(%id);
		return getGuiObjectExtent(%guiObject);
	}
	return getGuiObjectExtent(%id);
}

function Nova::findGuiTagControl(%groupID, %tagID)
{
	if(!strlen(%groupID)){echo("Nova::findGuiTagControl(groupID, tagID);");return;}
	if(!strlen(%tagID)){echo("Nova::findGuiTagControl(groupID, tagID);");return;}
	if(!isObject(%groupID)){echo("Nova::findGuiTagControl: group not found.");return;}
	if(*%tagID == "<INVALID TAG>"){echo("Nova::findGuiTagControl: invalid tag ID.");return;}
	$Nova::foundTagControl = "";
	
	function Nova::findGuiTagControl_INTERNAL(%groupID, %tagID)
	{
	while(getNextObject(%groupID, %iter))
	{
		%iter = getNextObject(%groupID, %iter);
		if(getNextObject(%iter, 0))
		{
			Nova::findGuiTagControl_INTERNAL(%iter, %tagID);
		}
		if(Nova::getGuiObjectControlID(%iter) == %tagID)
		{
			$Nova::foundTagControl = %iter; //this variable will be 'returned' by Nova::findGuiTagControl
			return true;
		}
	}
	}
	
	Nova::findGuiTagControl_INTERNAL(%groupID, %tagID);
	
	//Purge the callback function
	deleteFunctions("Nova::findGuiTagControl_INTERNAL");
	return $Nova::foundTagControl;
}

function Nova::getGuiObjectControlID(%id)
{
	if(!isObject(%id))
	{
		echo("Nova::getGuiObjectControlID: Object ", %id, " not found.");
		return 0;
	}
	if(!isNumeric(%id))
	{
		%guiObject = getGuiObjectID(%id);
		return getGuiObjectControlID(%guiObject);
	}
	return getGuiObjectControlID(%id);
}

function Nova::setGuiObjectPosition(%id, %x, %y)
{
	if(!isNumeric(%id))
	{
		%id = getGuiObjectID(%id);
		return setGuiObjectPosition(%id, %x, %y);
	}
	return setGuiObjectPosition(%id, %x, %y);
}

function Nova::setGuiObjectExtent(%id, %x, %y)
{
	if(!isNumeric(%id))
	{
		%id = getGuiObjectID(%id);
		return setGuiObjectExtent(%id, %x, %y);
	}
	return setGuiObjectExtent(%id, %x, %y);
}

function Nova::setGuiObjectOpaque(%id, %bool)
{
	if(!isNumeric(%id))
	{
		%id = getGuiObjectID(%id);
		return setGuiObjectOpaque(%id, %bool);
	}
	return setGuiObjectOpaque(%id, %bool);
}

function Nova::setGuiObjectBorder(%id, %bool)
{
	if(!isNumeric(%id))
	{
		%id = getGuiObjectID(%id);
		return setGuiObjectBorder(%id, %bool);
	}
	return setGuiObjectBorder(%id, %bool);
}

function Nova::setGuiObjectFillColor(%id, %index)
{
	if(!isNumeric(%id))
	{
		%id = getGuiObjectID(%id);
		return setGuiObjectFillColor(%id, %index);
	}
	return setGuiObjectFillColor(%id, %index);
}

function Nova::setGuiObjectHighlightColor(%id, %index)
{
	if(!isNumeric(%id))
	{
		%id = getGuiObjectID(%id);
		return setGuiObjectHighlightColor(%id, %index);
	}
	return setGuiObjectHighlightColor(%id, %index);
}

function Nova::setGuiObjectDisableColor(%id, %index)
{
	if(!isNumeric(%id))
	{
		%id = getGuiObjectID(%id);
		return setGuiObjectDisableColor(%id, %index);
	}
	return setGuiObjectDisableColor(%id, %index);
}

function Nova::setGuiObjectBorderColor(%id, %index)
{
	if(!isNumeric(%id))
	{
		%id = getGuiObjectID(%id);
		return setGuiObjectBorderColor(%id, %index);
	}
	return setGuiObjectBorderColor(%id, %index);
}

function Nova::setGuiObjectBorderSelectColor(%id, %index)
{
	if(!isNumeric(%id))
	{
		%id = getGuiObjectID(%id);
		return setGuiObjectBorderSelectColor(%id, %index);
	}
	return setGuiObjectBorderSelectColor(%id, %index);
}

function Nova::setGuiObjectBorderDisableColor(%id, %index)
{
	if(!isNumeric(%id))
	{
		%id = getGuiObjectID(%id);
		return setGuiObjectBorderDisableColor(%id, %index);
	}
	return setGuiObjectBorderDisableColor(%id, %index);
}

function Nova::guiObjectExpand(%id, %direction, %numPixels, %delay)
{
	if(!isObject(%id))
	{
		echo("Nova::guiObjectExpand: Object not found.");
		return;
	}
	
	if(!strlen(%direction) || !strlen(%numPixels))
	{
	echo("Nova::guiObjectExpand(id, up|down|left|right, numPixels, delay);");
	}
	
	String::Explode(Nova::getGuiObjectExtent(%id), ",", guiObjectExtent);
	if(%direction == left || %direction == right)
	{		
		%finalSize = $guiObjectExtent[0] + %numPixels;
	}
	if(%direction == up || %direction == down)
	{		
		%finalSize = $guiObjectExtent[1] + %numPixels;
	}
	
	if(!isNumeric(%id))
	{
		%id = getGuiObjectID(%id);
		Nova::guiObjectExpand_INTERNAL(%id, %direction, %numPixels, %delay, %finalSize);
	}
	Nova::guiObjectExpand_INTERNAL(%id, %direction, %numPixels, %delay, %finalSize);
}

function Nova::guiObjectExpand_INTERNAL(%id, %direction, %numPixels, %delay, %finaleSize)
{
	if(!isObject(%id))
	{
		return;
	}
	String::Explode(Nova::getGuiObjectExtent(%id), ",", guiObjectExtent);
	String::Explode(Nova::getGuiObjectPosition(%id), ",", guiObjectPosition);
	if(%numPixels > 0)
	{
		if(%direction == right)
		{	
			Nova::setGuiObjectExtent(%id, $guiObjectExtent[0]++, $guiObjectExtent[1]);
			Nova::setGuiObjectPosition(%id, $guiObjectPosition[0]--, $guiObjectPosition[1]);
		}
		if(%direction == left)
		{	
			Nova::setGuiObjectExtent(%id, $guiObjectExtent[0]++, $guiObjectExtent[1]);
		}
		if(%direction == up)
		{	
			Nova::setGuiObjectExtent(%id, $guiObjectExtent[0], $guiObjectExtent[1]++);
			Nova::setGuiObjectPosition(%id, $guiObjectPosition[0], $guiObjectPosition[1]--);
		}
		if(%direction == down)
		{	
			Nova::setGuiObjectExtent(%id, $guiObjectExtent[0], $guiObjectExtent[1]++);
		}
		if(%direction == left || %direction == right)
		{
			if(%finaleSize > $guiObjectExtent[0])
			{
				schedule("Nova::guiObjectExpand_INTERNAL(" @ %id @ "," @ %direction @ "," @ %numPixels @ "," @ %delay @ "," @ %finaleSize @ ");", %delay);
			}
		}
		if(%direction == up || %direction == down)
		{
			if(%finaleSize > $guiObjectExtent[1])
			{
				schedule("Nova::guiObjectExpand_INTERNAL(" @ %id @ "," @ %direction @ "," @ %numPixels @ "," @ %delay @ "," @ %finaleSize @ ");", %delay);
			}
		}
	}
	if(%numPixels < 0)
	{
		if(%direction == right)
		{	
			Nova::setGuiObjectExtent(%id, $guiObjectExtent[0]--, $guiObjectExtent[1]);
			Nova::setGuiObjectPosition(%id, $guiObjectPosition[0]++, $guiObjectPosition[1]);
		}
		if(%direction == left)
		{	
			Nova::setGuiObjectExtent(%id, $guiObjectExtent[0]--, $guiObjectExtent[1]);
		}
		if(%direction == up)
		{	
			Nova::setGuiObjectExtent(%id, $guiObjectExtent[0], $guiObjectExtent[1]--);
			Nova::setGuiObjectPosition(%id, $guiObjectPosition[0], $guiObjectPosition[1]++);
		}
		if(%direction == down)
		{	
			Nova::setGuiObjectExtent(%id, $guiObjectExtent[0], $guiObjectExtent[1]--);
		}
		if(%direction == left || %direction == right)
		{
			if(%finaleSize < $guiObjectExtent[0])
			{
				schedule("Nova::guiObjectExpand_INTERNAL(" @ %id @ "," @ %direction @ "," @ %numPixels @ "," @ %delay @ "," @ %finaleSize @ ");", %delay);
			}
		}
		if(%direction == up || %direction == down)
		{
			if(%finaleSize < $guiObjectExtent[1])
			{
				schedule("Nova::guiObjectExpand_INTERNAL(" @ %id @ "," @ %direction @ "," @ %numPixels @ "," @ %delay @ "," @ %finaleSize @ ");", %delay);
			}
		}
	}
}

function Nova::guiObjectMove(%id, %direction, %numPixels, %delay)
{
	if(!isObject(%id))
	{
		echo("Nova::guiObjectMove: Object not found.");
		return;
	}
	
	if(!strlen(%direction) || !strlen(%numPixels))
	{
	echo("Nova::guiObjectMove(id, up|down|left|right, numPixels, delay);");
	}
	String::Explode(Nova::getGuiObjectPosition(%id), ",", guiObjectPosition);
	if(%direction == left)
	{
		%endPoint = $guiObjectPosition[0] + %numPixels;
	}
	if(%direction == right)
	{
		%endPoint = $guiObjectPosition[0] - %numPixels;
	}
	if(%direction == up)
	{
		%endPoint = $guiObjectPosition[1] - %numPixels;
	}
	if(%direction == down)
	{
		%endPoint = $guiObjectPosition[1] + %numPixels;
	}
	
	if(!isNumeric(%id))
	{
		%id = getGuiObjectID(%id);
		Nova::guiObjectMove_INTERNAL(%id, %direction, %numPixels, %delay, %endPoint);
	}
	Nova::guiObjectMove_INTERNAL(%id, %direction, %numPixels, %delay, %endPoint);
}

function Nova::guiObjectMove_INTERNAL(%id, %direction, %numPixels, %delay, %endPoint)
{
	if(!isObject(%id))
	{
		return;
	}
	String::Explode(Nova::getGuiObjectPosition(%id), ",", guiObjectPosition);
	if(%numPixels > 0)
	{
		if(%direction == right)
		{	
			Nova::setGuiObjectPosition(%id, $guiObjectPosition[0]--, $guiObjectPosition[1]);
		}
		if(%direction == left)
		{	
			Nova::setGuiObjectPosition(%id, $guiObjectPosition[0]++, $guiObjectPosition[1]);
		}
		if(%direction == up)
		{	
			Nova::setGuiObjectPosition(%id, $guiObjectPosition[0], $guiObjectPosition[1]--);
		}
		if(%direction == down)
		{	
			Nova::setGuiObjectPosition(%id, $guiObjectPosition[0], $guiObjectPosition[1]++);
		}
		if(%direction == left)
		{
			if(%endPoint > $guiObjectPosition[0])
			{
				schedule("Nova::guiObjectMove_INTERNAL(" @ %id @ "," @ %direction @ "," @ %numPixels @ "," @ %delay @ "," @ %endPoint @ ");", %delay);
			}
		}
		if(%direction == right)
		{
			if(%endPoint < $guiObjectPosition[0])
			{
				schedule("Nova::guiObjectMove_INTERNAL(" @ %id @ "," @ %direction @ "," @ %numPixels @ "," @ %delay @ "," @ %endPoint @ ");", %delay);
			}
		}
		
		if(%direction == down)
		{
			if(%endPoint > $guiObjectPosition[1])
			{
				schedule("Nova::guiObjectMove_INTERNAL(" @ %id @ "," @ %direction @ "," @ %numPixels @ "," @ %delay @ "," @ %endPoint @ ");", %delay);
			}
		}
		
		if(%direction == up)
		{
			if(%endPoint < $guiObjectPosition[1])
			{
				schedule("Nova::guiObjectMove_INTERNAL(" @ %id @ "," @ %direction @ "," @ %numPixels @ "," @ %delay @ "," @ %endPoint @ ");", %delay);
			}
		}
	}
	if(%numPixels < 0)
	{
		if(%direction == right)
		{	
			Nova::setGuiObjectPosition(%id, $guiObjectPosition[0]++, $guiObjectPosition[1]);
		}
		if(%direction == left)
		{	
			Nova::setGuiObjectPosition(%id, $guiObjectPosition[0]--, $guiObjectPosition[1]);
		}
		if(%direction == up)
		{	
			Nova::setGuiObjectPosition(%id, $guiObjectPosition[0], $guiObjectPosition[1]++);
		}
		if(%direction == down)
		{	
			Nova::setGuiObjectPosition(%id, $guiObjectPosition[0], $guiObjectPosition[1]--);
		}
		if(%direction == left)
		{
			if(%endPoint < $guiObjectPosition[0])
			{
				schedule("Nova::guiObjectMove_INTERNAL(" @ %id @ "," @ %direction @ "," @ %numPixels @ "," @ %delay @ "," @ %endPoint @ ");", %delay);
			}
		}
		if(%direction == right)
		{
			if(%endPoint > $guiObjectPosition[0])
			{
				schedule("Nova::guiObjectMove_INTERNAL(" @ %id @ "," @ %direction @ "," @ %numPixels @ "," @ %delay @ "," @ %endPoint @ ");", %delay);
			}
		}
		if(%direction == down)
		{
			if(%endPoint < $guiObjectPosition[1])
			{
				schedule("Nova::guiObjectMove_INTERNAL(" @ %id @ "," @ %direction @ "," @ %numPixels @ "," @ %delay @ "," @ %endPoint @ ");", %delay);
			}
		}
		if(%direction == up)
		{
			if(%endPoint > $guiObjectPosition[1])
			{
				schedule("Nova::guiObjectMove_INTERNAL(" @ %id @ "," @ %direction @ "," @ %numPixels @ "," @ %delay @ "," @ %endPoint @ ");", %delay);
			}
		}
	}
}