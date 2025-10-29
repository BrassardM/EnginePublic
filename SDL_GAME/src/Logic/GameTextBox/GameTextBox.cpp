#include "GameTextBox.h"
GameTextBox::GameTextBox(AudioBuff* conf, OpenGLBases::Texture* textures, OpenGLBases::Font* font) : activated{false}, delay{false,true,SELECTDELAY,FunctionType::CONSTANT}, nextText{false, true, NEXTTEXTLENGTH , FunctionType::CONSTANT}, finished{false}, nextline{false}
{
	box = new Sprite(TEXTBOXOFFSETX, TEXTBOXOFFSETY, TEXTBOXSCALE,1.0f,textures);
	textrender = new Text(font,"", TEXTOFFSETX, TEXTOFFSETY,TEXTSCALE,TEXTCOLOR,TEXTDROPDIST,TEXTDROPCOLOR);
	confirm = new Sound(conf, TEXTCONFIRMVOLUME);
}

GameTextBox::~GameTextBox()
{
	delete box;
	delete textrender;
	delete confirm;
}

void GameTextBox::update(const bool& gonext, const bool& accelerateText)
{
	if (!activated) {
		return;
	}

	bool del = *delay || !delay.hasStarted();

	if (*nextText && (currentLetterIndex < current.size()) && !finished) {
		if (accelerateText) {
			nextText.changeLength(NEXTTEXTLENGTHFAST);
		}
		else {
			nextText.changeLength(NEXTTEXTLENGTH);
		}
		nextText.play();

		textrender->addLetter(current[currentLetterIndex]);
		currentLetterIndex++;
		
		if (textrender->getTextLengthOfLastLine() > MAXLINELENGTH) {
			textrender->addLetter('\n');
		}

		if (accelerateText && (currentLetterIndex < current.size())) {
			textrender->addLetter(current[currentLetterIndex]);
			currentLetterIndex++;
			if (textrender->getTextLengthOfLastLine() > MAXLINELENGTH) {
				textrender->addLetter('\n');
			}
		}

		if (currentLetterIndex >= current.size()) {
			currentTextIndex++;
			if (currentTextIndex < gtext.size()) {
				nextline = true;
			}
			else {
				finished = true;
			}
		}
	}


	if (gonext && del) {
		if (nextline) {
			nextline = false;
			current = *gtext[currentTextIndex];
			textrender->clearText();
			confirm->play();
			delay.play();
			currentLetterIndex = {};
		}
		if (finished) {
			disable();
			confirm->play();
		}
	}

	if (!gonext) {
		delay.stop();
	}
}

void GameTextBox::changeDoot(Sound* sound, AudioQueue* aq)
{
}

void GameTextBox::attachToScene(RenderQueue* rq, AudioQueue* aq)
{
	rq->push2d(box);
	rq->push2d(textrender);

	aq->pushSound(confirm);
}

void GameTextBox::activate(const std::vector<GText*>& text)
{
	gtext = text;
	current = *(text[0]);
	box->enable();
	textrender->enable();
	activated = true;
	textrender->clearText();
	delay.play();
	currentTextIndex = {};
	nextText.play();
	currentLetterIndex = {};
	finished = false;
	nextline = false;
	
	confirm->play();
}

bool GameTextBox::getActivated() const
{
	return activated;
}

void GameTextBox::disable() {
	box->disable();
	textrender->disable();
	activated = false;
	nextText.stop();
	delay.stop();
}