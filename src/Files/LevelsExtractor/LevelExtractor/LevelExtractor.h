#pragma once
#include "../../FileExtractor/FileExtractor.h"
#include "../Logic/Level/LevelStructs/LevelStructs.h"
#include <vector>
namespace LevelsExtractorComponent {
	class LevelExtractor : public FileExtractor {
	public:
		LevelExtractor(const std::string& filename);
		~LevelExtractor();

		std::vector<RawTile> getLevel() const;
		std::vector<RawLevelMesh> getRlm() const;
		std::vector<RawEventTile> getEvt() const;
		std::vector<RawEntID> getEid() const;
		std::vector<RawReflectFloor> getRRf() const;
		std::vector<RawOcced> getRoc() const;
		std::vector<RawAnimTile> getRat() const;
	private:
		std::vector<RawTile> level;
		enum currentCoord { x, y, z, w};
		enum currentState { coords, id, col };
		enum currentCorner { br, tl, cy };
		
		enum rlmState { pos, mn, mt, op, shd, shd_pos };
		enum eventState {epos, eid};
		
		enum rrfState {tiley, texName, coordRRF};

		std::vector<RawLevelMesh> rlm;
		std::vector<RawEventTile> evt;
		std::vector<RawEntID> red;
		std::vector<RawReflectFloor> rrf;
		std::vector<RawOcced> roc;
		std::vector<RawAnimTile> rat;
	};
}