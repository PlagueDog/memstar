//bind(joystick0, make, button4, TO, "echo(LeftBumper);");
//bind(joystick0, make, button1, TO,  "echo(right);");
//bind(joystick0, make, button2, TO,  "echo(left);");
//bind(joystick0, make, button3, TO,  "echo(up);");
//bind(joystick0, make, button0, TO,  "echo(down);");
//bind(joystick0, make, button5, TO,  "echo(RightBumper);");
//bind(joystick0, make, button6, TO,  "echo(start);");
//bind(joystick0, make, button7, TO,  "echo(select);");
//bind(joystick0, make, button8, TO,  "echo(LeftAnalogDown);");
//bind(joystick0, make, button9, TO,  "echo(RightAnalogDown);");
//bind(joystick0, make, button10, TO,  "echo(LaunchButton);");
//bind(joystick0, make, button11, TO,  "echo(ScreenshotButton);");
//bind(joystick0, make, button12, TO,  "echo(button12);");
//bind(joystick0, make, button13, TO,  "echo(button13);");

//bind(joystick0, make, button1, TO,  "$gamepadActiveInput=1;Nova::GamepadCursor(right);");
//bind(joystick0, break, button1, TO, "$gamepadActiveInput=0;");
//
//bind(joystick0, make, button2, TO,  "$gamepadActiveInput=1;Nova::GamepadCursor(left);");
//bind(joystick0, break, button2, TO, "$gamepadActiveInput=0;");
//
//bind(joystick0, make, button3, TO,  "$gamepadActiveInput=1;Nova::GamepadCursor(up);");
//bind(joystick0, break, button3, TO, "$gamepadActiveInput=0;");
//
//bind(joystick0, make, button0, TO,  "$gamepadActiveInput=1;Nova::GamepadCursor(down);");
//bind(joystick0, break, button0, TO, "$gamepadActiveInput=0;");

//bind(keyboard0, make, numpad8, TO,  "client::sendKeyInput(up);");
//bind(keyboard0, make, numpad2, TO,  "client::sendKeyInput(down);");
//bind(keyboard0, make, numpad4, TO,  "client::sendKeyInput(left);");
//bind(keyboard0, make, numpad6, TO,  "client::sendKeyInput(right);");

//for(%i=-1;%i<8;%i++)
//{
//bind(joystick @ %i, make, button6, TO,  "client::sendKeyInput(enter);");
//bind(joystick @ %i, make, button7, TO,  "client::sendKeyInput(enter);");
//bind(joystick0, make, button4, TO,  "client::sendKeyInput(tab);");
//bind(joystick0, make, button5, TO,  "client::sendKeyInput(tab);");
//bind(joystick0, make, button6, TO,  "gamepad::HandleStartButton();");
//bind(joystick0, make, button7, TO,  "client::sendKeyInput(enter);");
//}

//bind(joystick0, make, button3, TO,  "client::sendKeyInput(up);");
//bind(joystick0, make, button0, TO,  "client::sendKeyInput(down);");
//bind(joystick0, make, button2, TO,  "client::sendKeyInput(left);");
//bind(joystick0, make, button1, TO,  "client::sendKeyInput(right);");
//bind(joystick0, make, button6, TO,  "client::sendKeyInput(enter);");
//bind(joystick0, make, button4, TO,  "client::sendKeyInput(tab);");
//bind(joystick0, make, button5, TO,  "client::sendKeyInput(tab);");

bind(joystick0, make, button6, TO,  "client::sendKeyInput(escape);");

function gamepad::handleAButton()
{
	if(Nova::findGuiTagControl(0,IDDLG_EXIT) || !isObject(playgui))
	{
		client::sendMouseButtonInput(left);
	}
}

function Nova::XinputShell(%bool)
{
	if(%bool)
	{
		initXinputCursor();
		//bind(joystick0, make, button0, TO,  "client::sendMouseButtonInput(left);");
	}
	else
	{
		stopXinputCursor();
		unbind(joystick0, make, button0);
	}
}

function gamepad::handleAButton()
{
	client::sendMouseButtonInput(left);
}

function playGUI::onClose::novaFunction()
{
	Nova::XinputShell(true);
}

Nova::XinputShell(true);

//ScriptGL Keyboard
function gamepad::drawKeyboard()
{
	glEnable( $GL_TEXTURE_2D );
	glTexEnvi( $GL_BLEND );	
	glColor4ub( 255,255,255,64);
	
	%StartX = 1; //(Left edge of the keyboard)
	$StartY = 350; //(Top edge of the keyboard)
	%W = 45; //(Width of a standard key)
	%H = 30; //(Height of a standard key)
	%Gap = 5; //(Space between keys)
	//glDrawTexture( "ButtonFrame.tga", $GLEX_ROTATED, 1, 1, 1,1);
	glRectangle(%StartX, $StartY, %W, %H); 					 //Esc
	glRectangle(%StartX + (%W + %Gap), $StartY, %W, %H);     //Q
	glRectangle(%StartX + (%W + %Gap) * 2, $StartY, %W, %H); //W
	glRectangle(%StartX + (%W + %Gap) * 3, $StartY, %W, %H); //E
	glRectangle(%StartX + (%W + %Gap) * 4, $StartY, %W, %H); //R
	glRectangle(%StartX + (%W + %Gap) * 5, $StartY, %W, %H); //T
	glRectangle(%StartX + (%W + %Gap) * 6, $StartY, %W, %H); //Y
	glRectangle(%StartX + (%W + %Gap) * 7, $StartY, %W, %H); //U
	glRectangle(%StartX + (%W + %Gap) * 8, $StartY, %W, %H); //I
	glRectangle(%StartX + (%W + %Gap) * 9, $StartY, %W, %H); //O
	glRectangle(%StartX + (%W + %Gap) * 10, $StartY, %W, %H);//P
	glRectangle(%StartX + (%W + %Gap) * 11, $StartY, %W, %H);//[
	glRectangle(%StartX + (%W + %Gap) * 12, $StartY, %W, %H);//]
	glRectangle(%StartX + (%W + %Gap) * 13, $StartY, %W * 2, %H);//Backspace
	glRectangle(%StartX + (%W + %Gap) * 14 + %W, $StartY, %W, %H);//Home
	
	glRectangle(%StartX, $StartY + (%H + %Gap), %W * 1.5, %H);//Tab
	glRectangle(%StartX + (%W + %Gap) * 1.5, $StartY + (%H + %Gap), %W, %H);//A
	glRectangle(%StartX + (%W + %Gap) * 2.5, $StartY + (%H + %Gap), %W, %H);//S
	glRectangle(%StartX + (%W + %Gap) * 3.5, $StartY + (%H + %Gap), %W, %H);//D
	glRectangle(%StartX + (%W + %Gap) * 4.5, $StartY + (%H + %Gap), %W, %H);//F
	glRectangle(%StartX + (%W + %Gap) * 5.5, $StartY + (%H + %Gap), %W, %H);//G
	glRectangle(%StartX + (%W + %Gap) * 6.5, $StartY + (%H + %Gap), %W, %H);//H
	glRectangle(%StartX + (%W + %Gap) * 7.5, $StartY + (%H + %Gap), %W, %H);//J
	glRectangle(%StartX + (%W + %Gap) * 8.5, $StartY + (%H + %Gap), %W, %H);//K
	glRectangle(%StartX + (%W + %Gap) * 9.5, $StartY + (%H + %Gap), %W, %H);//L
	glRectangle(%StartX + (%W + %Gap) * 10.5, $StartY + (%H + %Gap), %W, %H);//;
	glRectangle(%StartX + (%W + %Gap) * 11.5, $StartY + (%H + %Gap), %W, %H);//'
	glRectangle(%StartX + (%W + %Gap) * 12.5, $StartY + (%H + %Gap), %W * 1.5, %H);//Enter
	glRectangle(%StartX + (%W + %Gap) * 14 + %W, $StartY + (%H + %Gap), %W, %H);//PgUp
	
	glRectangle(%StartX, $StartY + (%H + %Gap) * 2, %W * 1.8, %H);//Shift
	glRectangle(%StartX + (%W + %Gap) * 1.8, $StartY + (%H + %Gap) * 2, %W, %H);//Z 
	glRectangle(%StartX + (%W + %Gap) * 2.8, $StartY + (%H + %Gap) * 2, %W, %H);//X 
	glRectangle(%StartX + (%W + %Gap) * 3.8, $StartY + (%H + %Gap) * 2, %W, %H);//C 
	glRectangle(%StartX + (%W + %Gap) * 4.8, $StartY + (%H + %Gap) * 2, %W, %H);//V 
	glRectangle(%StartX + (%W + %Gap) * 5.8, $StartY + (%H + %Gap) * 2, %W, %H);//B 
	glRectangle(%StartX + (%W + %Gap) * 6.8, $StartY + (%H + %Gap) * 2, %W, %H);//N 
	glRectangle(%StartX + (%W + %Gap) * 7.8, $StartY + (%H + %Gap) * 2, %W, %H);//M 
	glRectangle(%StartX + (%W + %Gap) * 8.8, $StartY + (%H + %Gap) * 2, %W, %H);//< 
	glRectangle(%StartX + (%W + %Gap) * 9.8, $StartY + (%H + %Gap) * 2, %W, %H);//> 
	glRectangle(%StartX + (%W + %Gap) * 10.8, $StartY + (%H + %Gap) * 2, %W, %H);//? 
	glRectangle(%StartX + (%W + %Gap) * 11.8, $StartY + (%H + %Gap) * 2, %W * 2, %H);//Shift
	glRectangle(%StartX + (%W + %Gap) * 14 + %W, $StartY + (%H + %Gap) * 2, %W, %H);//Up Arrow
	glRectangle(%StartX + (%W + %Gap) * 15 + %W, $StartY + (%H + %Gap) * 2, %W, %H);//PgDn
	
	glRectangle(%StartX, $StartY + (%H + %Gap) * 3, %W, %H);//Ctrl
	glRectangle(%StartX + (%W + %Gap), $StartY + (%H + %Gap) * 3, %W, %H);//Win
	glRectangle(%StartX + (%W + %Gap) * 2, $StartY + (%H + %Gap) * 3, %W, %H);//Alt 
	glRectangle(%StartX + (%W + %Gap) * 3, $StartY + (%H + %Gap) * 3, %W * 6, %H);//Space
	glRectangle(%StartX + (%W + %Gap) * 9, $StartY + (%H + %Gap) * 3, %W, %H);//Menu
	glRectangle(%StartX + (%W + %Gap) * 10, $StartY + (%H + %Gap) * 3, %W, %H);//Fn
	glRectangle(%StartX + (%W + %Gap) * 11.5, $StartY + (%H + %Gap) * 3, %W, %H);//Left Arrow 
	glRectangle(%StartX + (%W + %Gap) * 12.5, $StartY + (%H + %Gap) * 3, %W, %H);//Down Arrow 
	glRectangle(%StartX + (%W + %Gap) * 13.5, $StartY + (%H + %Gap) * 3, %W, %H);//Right Arrow
}

function ScriptGL::gamepad::onPostDraw()
{
	//if($gamepadDrawKeyboard)
	//{
		//gamepad::drawKeyboard();
	//}
}

function isCursorInRect(%x1, %x2, %y1, %y2) 
{
	if(!strlen(%x1)||!strlen(%x2)||!strlen(%y1)||!strlen(%y2))
	{
		echo("isCursorInRect( x1, x2, y1, y2);");
		return false;
	}
    if ($Nova::cursorLocX >= %x1 && $Nova::cursorLocX <= %x2 && $Nova::cursorLocY >= %y1 && $Nova::cursorLocY <= %y2) 
    {
        return true;
    }
	return false;
}