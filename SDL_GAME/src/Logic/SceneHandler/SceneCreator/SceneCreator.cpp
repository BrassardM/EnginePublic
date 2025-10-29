#include "SceneCreator.h"
#include <iostream>
#include "../../Entity/MovingEntity/MovingEntity.h"
#include "../../Script/ScriptConstants.h"
#include "../../Menu/MenuScreen/DemoScreen/DemoScreen.h"


SceneCreator::SceneCreator(TextureHandler& _tHand, ModelHandler& _mHand, FontHandler& _fHand, ABHandler& _abHand, GTextHandler& _gtHand, LevelHandler& _lHand, ShaderHandler& _sHand, Flags& _flags) : tHand(_tHand), mHand(_mHand), fHand(_fHand), abHand(_abHand), gtHand(_gtHand), lHand(_lHand), sHand(_sHand), gtb(nullptr), scenes{}, flags(_flags)
{
}

SceneCreator::~SceneCreator()
{
	for (Scene* sc : scenes) {
		delete sc;
	}
	delete ts;
	delete gtb;
	delete ta;
	delete menu;
}

void SceneCreator::createScenes()
{
	//create tileset
	ts = new Tileset(
		{
			{"flat","checker"},

			{"block0","checker"},
			{"block1","checker"},
			{"block2","checker"},
			{"block3","checker"},
			
			{"corner0","checker"},
			{"corner1","checker"},
			{"corner2","checker"},
			{"corner3","checker"},
			
			{"stair0","checker"},
			{"stair1","checker"},
			{"stair2","checker"},
			{"stair3","checker"},
		}
	);

	ta = new TilesetAnimated(ts->passMH(),ts->passTH(),
		{
			{"flat","anim",4,1,50},
		}
	);
	//create game textbox
	gtb = new GameTextBox(abHand["01select"], tHand["00messagebox"], fHand["pkmn"]);
	//create menu
	MenuButton::attachTextures(tHand["00pausebox"], tHand["00pauseselectionbox"]);
	{
		DemoScreen* demoscreen = new DemoScreen(tHand["00bg"]);
		DemoScreen* demoscreen2 = new DemoScreen(tHand["00bg"]);
		DemoScreen* demoscreen3 = new DemoScreen(tHand["00bg"]);

		MenuButton* settingsbutton = new MenuButton({-0.4f,0.1f},tHand["00settings"],"Settings",demoscreen);
		MenuButton* randombutton = new MenuButton({ 0.4f,0.1f }, tHand["00demomenu"], "Random", demoscreen2);
		MenuButton* savebutton = new MenuButton({ 0.0f,-0.3f }, tHand["00save"], "Save", demoscreen3);
		
		settingsbutton->loadNextButtons(randombutton, randombutton, savebutton, savebutton);
		randombutton->loadNextButtons(settingsbutton, settingsbutton, savebutton, savebutton);
		savebutton->loadNextButtons(settingsbutton, randombutton, settingsbutton, randombutton);
		
		menu = new Menu{ {settingsbutton,randombutton,savebutton},tHand["00pause"],fHand["pkmn"],abHand["01select"],abHand["01switch"] };
	}


	//create scenes
		//scene 0
	{
		SceneTypes::GameMap* gm = new SceneTypes::GameMap(menu,{0,0,1},abHand["01music"], ts, ta, lHand["level0"], tHand["00bg"], tHand["00player"], abHand["00buzz"], les, egs, gtb, tHand["00shadow"], mHand["shadowmodel"]);
		scenes.push_back(gm);
		Teleporter* te = new Teleporter(1, true, lHand["level0"], gm->getPlayer(), {0,0,0});
		les.addLevel(te);
		gsc.createScriptCol(0, flags, gtb, gm->getPlayer(), {},lHand["level0"],gm);
		gsc[0]->createScript(0,{SCRIPT_0});
		gsc.getScript(0,0)->setAddText({{gtHand["00dummytext"],gtHand["00dummytext2"]}});
		ScriptNPC* tn = new ScriptNPC(1, tHand["00npc2"], 1, 0, 0, gsc.getScript(0, 0), gm->getPlayer(), tHand["00shadow"], mHand["shadowmodel"], true, false);
		MovingEntity* me = new MovingEntity(2, tHand["00npc3"], 4, 2, 8, { {4,0,6},{4,1,7},{4,2,8} },30,tHand["00shadow"], mHand["shadowmodel"]);
		egs.addEntity(tn);
		egs.addEntity(me);
	}
		//scene 1
	{
		
	}

	//connect scenes
	{

	}
}

Scene* SceneCreator::start()
{
	return scenes[0];
}
