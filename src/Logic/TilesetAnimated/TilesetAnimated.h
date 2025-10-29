#pragma once
#include "../Graphic/RenderQueue/RenderQueue.h"
#include "../Audio/AudioQueue/AudioQueue.h"

#include "../../Graphic/Renderer/ParentWorldObject/ParentWorldObject.h"

#include "../../Graphic/2DObjects/AnimatedOverlay/AnimatedOverlay.h"
#include "../../Graphic/2DObjects/AnimatedSprite/AnimatedSprite.h"
#include "../../Graphic/2DObjects/InstancedSprite/InstancedSprite.h"
#include "../../Graphic/2DObjects/Text/Text.h"
#include "../../Graphic/2DObjects/Overlay/Overlay.h"
#include "../../Graphic/2DObjects/Sprite/Sprite.h"
#include "../../Graphic/2DObjects/NoDepthObject/NoDepthObject.h"

#include "../../Graphic/3DObjects/AnimatedBillboard/AnimatedBillboard.h"
#include "../../Graphic/3DObjects/AnimatedInstancedMesh/AnimatedInstancedMesh.h"
#include "../Graphic/3DObjects/AnimatedMesh/AnimatedMesh.h"
#include "../../Graphic/3DObjects/InstancedMesh/InstancedMesh.h"
#include "../../Graphic/3DObjects/Mesh/Mesh.h"
#include "../../Graphic/3DObjects/Rfl/Rfl.h"
#include "../../Graphic/3DObjects/Outline/Outline.h"
#include "../../Graphic/3DObjects/ColorMesh/ColorMesh.h"


#include "../Timelines/Timeline/Timeline.h"
#include "../Timelines/StateTimeline/StateTimeline.h"

#include "../../Graphic/Handlers/ModelHandler/ModelHandler.h"
#include "../../Graphic/Handlers/TextureHandler/TextureHandler.h"

#include <unordered_set>
#include <map>

struct AnimatedTileRaw {
	std::string modelname;
	std::string texturename;
	unsigned int framesX;
	unsigned int framesY;
	unsigned int cyclespeed = ANIMATEDTILESETCYCLESPEED;
};

struct AnimatedTile {
	AnimatedInstancedMesh* mesh;
	StateTimeline* cyclespeed;
};

class TilesetAnimated {
public:
	TilesetAnimated(ModelHandler& tilesetmodels, TextureHandler& tilesettextures, const std::vector<AnimatedTileRaw>& tileset);
	~TilesetAnimated();

	void addPos(const std::string& tile, const glm::vec3& position);
	void clearPos();

	void giveRenderQueue(RenderQueue* rq);

	void update();
private:
	ModelHandler& mh;
	TextureHandler& th;

	RenderQueue* rq;

	std::unordered_map<std::string, AnimatedTile> tiles;
	std::unordered_set<std::string> used;
};