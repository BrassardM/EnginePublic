#pragma once
#include "../Graphic/RenderQueue/RenderQueue.h"
#include "../Audio/AudioQueue/AudioQueue.h"

#include "../../../Graphic/Renderer/ParentWorldObject/ParentWorldObject.h"
#include "../../../Graphic/Renderer/RenderFolder/RenderFolder.h"

#include "../../../Graphic/2DObjects/AnimatedOverlay/AnimatedOverlay.h"
#include "../../../Graphic/2DObjects/AnimatedSprite/AnimatedSprite.h"
#include "../../../Graphic/2DObjects/InstancedSprite/InstancedSprite.h"
#include "../../../Graphic/2DObjects/Text/Text.h"
#include "../../../Graphic/2DObjects/Overlay/Overlay.h"
#include "../../../Graphic/2DObjects/Sprite/Sprite.h"
#include "../../../Graphic/2DObjects/NoDepthObject/NoDepthObject.h"

#include "../../../Graphic/3DObjects/AnimatedBillboard/AnimatedBillboard.h"
#include "../../../Graphic/3DObjects/AnimatedInstancedMesh/AnimatedInstancedMesh.h"
#include "../../../Graphic/3DObjects/AnimatedMesh/AnimatedMesh.h"
#include "../../../Graphic/3DObjects/InstancedMesh/InstancedMesh.h"
#include "../../../Graphic/3DObjects/Mesh/Mesh.h"
#include "../../../Graphic/3DObjects/Rfl/Rfl.h"
#include "../../../Graphic/3DObjects/Outline/Outline.h"
#include "../../../Graphic/3DObjects/ColorMesh/ColorMesh.h"


#include "../../Timelines/Timeline/Timeline.h"
#include "../../Timelines/StateTimeline/StateTimeline.h"
#include "../../Tileset/Tileset.h"
#include "../../TilesetAnimated/TilesetAnimated.h"

#include "../../Random/Random.h"

#include <vector>

class Scene {
public:
	Scene();
	void attachScenesChange(std::vector<Scene*> change);

	virtual ~Scene() = default;

	virtual void beginScene() = 0;
	virtual void endScene() = 0;

	virtual void play(bool* inputs) = 0;
	Scene* nextScene() const;
	bool getChange() const;

	int specificChange(Scene* next);

	RenderQueue* getRenderQueue();
	AudioQueue* getAudioQueue();
	void requestChangeScene(int index);

protected:
	void initChange();

	//queue
	RenderQueue* renderQueue;
	AudioQueue* audioQueue;
private:
	//scene changing
	bool changeScene;
	unsigned int sceneChangeIndex;
	std::vector<Scene*> sceneChange;
};