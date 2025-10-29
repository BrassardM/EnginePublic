#include "LevelExtractor.h"
#include <string>
#include <algorithm>

LevelsExtractorComponent::LevelExtractor::LevelExtractor(const std::string& filename) : FileExtractor{ filename }
{
	std::list<std::string> raw = read();
	for (std::string line : raw) {
		if (line[0] == 't' && line[1] == ' ') {
			glm::ivec3 pos;
			std::string tilename;
			TileType tileType;
			std::string currentNum = {};
			currentState cs = currentState::coords;
			currentCoord cc = currentCoord::x;
			for (int i = 2; i < line.length(); i++) {
				switch (cs) {
				case (coords):
					if (line[i] == ':') {
						cs = currentState::id;
					}
					else {
						switch (cc) {
						case (x):
							if (line[i] == ' ') {
								cc = currentCoord::y;
								pos.x = std::stoi(currentNum);
								currentNum = {};
							}
							else {
								if (line[i] != ' ') {
									currentNum += line[i];
								}
							}
							break;
						case (y):
							if (line[i] == ' ') {
								cc = currentCoord::z;
								pos.y = std::stoi(currentNum);
								currentNum = {};
							}
							else {
								if (line[i] != ' ') {
									currentNum += line[i];
								}
							}
							break;
						case (z):
							if (line[i] == ' ') {
								pos.z = std::stoi(currentNum);
								currentNum = {};
							}
							else {
								if (line[i] != ' ') {
									currentNum += line[i];
								}
							}
							break;
						}
					}
					break;
				case (id):
					if (line[i] == ':') {
						cs = currentState::col;
					}
					else {
						if (line[i] != ' ') {
							tilename += line[i];
						}
					}
					break;
				case (col):
					if (line[i] == 'c') {
						tileType = TileType::Collision;
					}
					else if (line[i] == 'w') {
						tileType = TileType::Walkable;
					}
					else if (line[i] == 'u') {
						tileType = TileType::StairsUp;
					}
					else if (line[i] == 'l') {
						tileType = TileType::StairsLeft;
					}
					else if (line[i] == 'r') {
						tileType = TileType::StairsRight;
					}
					else if (line[i] == 'd') {
						tileType = TileType::StairsDown;
					}
					break;
				}
			}
			level.push_back({ pos,tilename,tileType });
		}
		else if (line[0] == 'f' && line[1] == ' ') {
			currentState cs = currentState::coords;
			currentCorner cc = currentCorner::br;
			int corners[4] = {};
			int y;
			std::string tilename;
			TileType tileType;
			bool isX = false;
			std::string currentNum = {};
			for (int i = 2; i < line.length(); i++) {
				switch (cs) {
				case(coords):
					switch (cc) {
					case(br):
						if (line[i] == ':') {
							cc = tl;
						}
						else {
							if (line[i] == ' ' && currentNum != std::string{}) {
								if (isX == false) {
									corners[0] = std::stoi(currentNum);
									isX = true;
								}
								else {
									corners[1] = std::stoi(currentNum);
									isX = false;
								}
								currentNum = {};
							}
							else {
								currentNum += line[i];
							}
						}
						break;
					case(tl):
						if (line[i] == ':') {
							cc = currentCorner::cy;
						}
						else {
							if (line[i] == ' ' && currentNum != std::string{}) {
								if (isX == false) {
									corners[2] = std::stoi(currentNum);
									isX = true;
								}
								else {
									corners[3] = std::stoi(currentNum);
									isX = false;
								}
								currentNum = {};
							}
							else {
								currentNum += line[i];
							}
						}
						break;
					case(currentCorner::cy):
						if (line[i] == ':') {
							cc = currentCorner::tl;
							cs = currentState::id;
						}
						else {
							if (line[i] == ' ' && currentNum != std::string{}) {
								y = std::stoi(currentNum);
								currentNum = {};
							}
							else {
								currentNum += line[i];
							}
						}
						break;
					}
					break;
				case (id):
					if (line[i] == ':') {
						cs = col;
					}
					else {
						if (line[i] != ' ') {
							tilename += line[i];
						}
					}
					break;
				case (col):
					if (line[i] == 'c') {
						tileType = TileType::Collision;
					}
					else if (line[i] == 'w') {
						tileType = TileType::Walkable;
					}
					else if (line[i] == 'u') {
						tileType = TileType::StairsUp;
					}
					else if (line[i] == 'l') {
						tileType = TileType::StairsLeft;
					}
					else if (line[i] == 'r') {
						tileType = TileType::StairsRight;
					}
					else if (line[i] == 'd') {
						tileType = TileType::StairsDown;
					}
					break;
				}
			}
			for (int x = std::min(corners[0], corners[2]); x <= std::max(corners[0], corners[2]); x++) {
				for (int z = std::min(corners[1], corners[3]); z <= std::max(corners[1], corners[3]); z++) {
					level.push_back({ {x,y,z}, tilename, tileType });
				}
			}
		}
		else if (line[0] == 'm' && line[1] == ' ') {
			glm::ivec3 mainpos;
			glm::ivec3 offpos;
			std::vector<glm::ivec3> occupiedpos;
			std::vector<glm::ivec3> shadpos;
			std::string modelname;
			std::string texturename;
			rlmState rs = rlmState::pos;
			currentCoord cc = x;
			std::string currentNum;
			bool shad = false;
			std::string shadname = {};

			for (int i = 2; i < line.length(); i++) {
				switch (rs) {
				case(pos):
					if (line[i] == ':') {
						rs = mn;
					}
					else {
						switch (cc) {
						case (x):
							if (line[i] == ' ') {
								cc = currentCoord::y;
								mainpos.x = std::stoi(currentNum);
								currentNum = {};
							}
							else {
								if (line[i] != ' ') {
									currentNum += line[i];
								}
							}
							break;
						case (y):
							if (line[i] == ' ') {
								cc = currentCoord::z;
								mainpos.y = std::stoi(currentNum);
								currentNum = {};
							}
							else {
								if (line[i] != ' ') {
									currentNum += line[i];
								}
							}
							break;
						case (z):
							if (line[i] == ' ') {
								mainpos.z = std::stoi(currentNum);
								currentNum = {};
							}
							else {
								if (line[i] != ' ') {
									currentNum += line[i];
								}
							}
							break;
						}
					}
					break;
				case (mn):
					if (line[i] == ':') {
						rs = mt;
					}
					else if (line[i] != ' ') {
						modelname += line[i];
					}
					break;
				case (mt):
					if (line[i] == ':') {
						rs = op;
						cc = w;
					}
					else if (line[i] != ' ') {
						texturename += line[i];
					}
					break;
				case (op):
					if (line[i] == '|') {
						occupiedpos.push_back({ mainpos.x + offpos.x, mainpos.y + offpos.y, mainpos.z + offpos.z });
					}
					else if (line[i] == ':') {
						occupiedpos.push_back({ mainpos.x + offpos.x, mainpos.y + offpos.y, mainpos.z + offpos.z });
						rs = shd;
					}
					else {
						switch (cc) {
						case (x):
							if (line[i] == ' ') {
								cc = currentCoord::y;
								offpos.x = std::stoi(currentNum);
								currentNum = {};
							}
							else {
								if (line[i] != ' ') {
									currentNum += line[i];
								}
							}
							break;
						case (y):
							if (line[i] == ' ') {
								cc = currentCoord::z;
								offpos.y = std::stoi(currentNum);
								currentNum = {};
							}
							else {
								if (line[i] != ' ') {
									currentNum += line[i];
								}
							}
							break;
						case (z):
							if (line[i] == ' ') {
								offpos.z = std::stoi(currentNum);
								currentNum = {};
								cc = currentCoord::w;
							}
							else {
								if (line[i] != ' ') {
									currentNum += line[i];
								}
							}
							break;
						case(w):
							if (line[i] == ' ') {
								cc = currentCoord::x;
							}
						}
					}
					break;
				case (shd):
					if (line[i] == ':') {
						rs = shd_pos;
					}
					else if (line[i] != ' ') {
						shad = true;
						shadname += line[i];
					}
					break;
				case (shd_pos):
					if (line[i] == '|') {
						shadpos.push_back({ mainpos.x + offpos.x, mainpos.y + offpos.y, mainpos.z + offpos.z });
					}
					else {
						switch (cc) {
						case (x):
							if (line[i] == ' ') {
								cc = currentCoord::y;
								offpos.x = std::stoi(currentNum);
								currentNum = {};
							}
							else {
								if (line[i] != ' ') {
									currentNum += line[i];
								}
							}
							break;
						case (y):
							if (line[i] == ' ') {
								cc = currentCoord::z;
								offpos.y = std::stoi(currentNum);
								currentNum = {};
							}
							else {
								if (line[i] != ' ') {
									currentNum += line[i];
								}
							}
							break;
						case (z):
							if (line[i] == ' ') {
								offpos.z = std::stoi(currentNum);
								currentNum = {};
								cc = currentCoord::w;
							}
							else {
								if (line[i] != ' ') {
									currentNum += line[i];
								}
							}
							break;
						case(w):
							if (line[i] == ' ') {
								cc = currentCoord::x;
							}
						}
					}
					break;


				}
			}
			if (rs == op) {
				occupiedpos.push_back({ mainpos.x + offpos.x, mainpos.y + offpos.y, mainpos.z + offpos.z });
			}
			else if (rs == shd_pos) {
				shadpos.push_back({ mainpos.x + offpos.x, mainpos.y + offpos.y, mainpos.z + offpos.z });
			}
			rlm.push_back({ mainpos,modelname,texturename, occupiedpos, shad, shadname, shadpos });
		}
		if (line[0] == 'e' && line[1] == ' ') {
			glm::ivec3 pos;
			std::string currentNum = {};
			LevelEventID lid;
			eventState es = epos;
			currentCoord cc = x;
			for (int i = 2; i < line.length(); i++) {
				switch (es) {
				case(epos):
					if (line[i] == ':') {
						es = eid;
					}
					else {
						switch (cc) {
						case (x):
							if (line[i] == ' ') {
								cc = currentCoord::y;
								pos.x = std::stoi(currentNum);
								currentNum = {};
							}
							else {
								if (line[i] != ' ') {
									currentNum += line[i];
								}
							}
							break;
						case (y):
							if (line[i] == ' ') {
								cc = currentCoord::z;
								pos.y = std::stoi(currentNum);
								currentNum = {};
							}
							else {
								if (line[i] != ' ') {
									currentNum += line[i];
								}
							}
							break;
						case (z):
							if (line[i] == ' ') {
								pos.z = std::stoi(currentNum);
								currentNum = {};
							}
							else {
								if (line[i] != ' ') {
									currentNum += line[i];
								}
							}
							break;
						}
					}
					break;
				case(eid):
					if (line[i] != ' ') {
						currentNum += line[i];
					}
					break;
				}
			}
			lid = LevelEventID(std::stoul(currentNum));
			evt.push_back({ pos,lid });
		}
		if (line[0] == 'n' && line[1] == ' ') {
			std::string currentNum = {};
			EntityID id;
			for (int i = 2; i < line.length(); i++) {
				currentNum += line[i];
			}
			id = EntityID(std::stoul(currentNum));
			red.push_back({ id });
		}
		if (line[0] == 'r' && line[1] == ' ') {
			rrfState rs = tiley;
			bool inZ = false;
			bool firstSpace = true;
			int y;
			std::vector<glm::ivec2> posToRem;
			std::vector<std::vector<glm::ivec2>> posTotal;
			std::vector<std::string> texNames;
			std::string currentNum;
			std::string currentTextName;
			int x;
			int z;

			for (int i = 2; i < line.length(); i++) {
				switch (rs) {
				case(tiley):
					if (line[i] == ':') {
						y = std::stoi(currentNum);
						currentNum = {};
						rs = texName;
					}
					else if (line[i] != ' ') {
						currentNum += line[i];
					}
					break;
				case(texName):
					if (line[i] == ':') {
						texNames.push_back(currentTextName);
						rs = coordRRF;
						currentTextName = {};
					}
					else if (line[i] != ' ') {
						currentTextName += line[i];
					}
					break;
				case(coordRRF):
					if (inZ) {
						if (line[i] == '|') {
							inZ = false;
							z = std::stoi(currentNum);
							currentNum = {};
							posToRem.push_back({ x,z });
						}
						else if (line[i] == ':') {
							inZ = false;
							z = std::stoi(currentNum);
							currentNum = {};
							posToRem.push_back({ x,z });
							posTotal.push_back(posToRem);
							posToRem = {};
							rs = texName;
						}
						else if (line[i] != ' ') {
							currentNum += line[i];
						}
					}
					else {
						if (line[i] == ' ' && !firstSpace) {
							firstSpace = true;
							inZ = true;
							x = std::stoi(currentNum);
							currentNum = {};
						}
						else if (line[i] != ' ') {
							currentNum += line[i];
							firstSpace = false;
						}
					}
					break;
				}
			}
			z = std::stoi(currentNum);
			currentNum = {};
			posToRem.push_back({ x,z });
			posTotal.push_back(posToRem);

			rrf.push_back({ float(y),y, posTotal,texNames });
		}
		else if (line[0] == 'o' && line[1] == ' ') {
			glm::ivec3 pos;
			std::string currentNum = {};
			eventState es = epos;
			currentCoord cc = x;
			for (int i = 2; i < line.length(); i++) {
				switch (cc) {
				case (x):
					if (line[i] == ' ') {
						cc = currentCoord::y;
						pos.x = std::stoi(currentNum);
						currentNum = {};
					}
					else {
						if (line[i] != ' ') {
							currentNum += line[i];
						}
					}
					break;
				case (y):
					if (line[i] == ' ') {
						cc = currentCoord::z;
						pos.y = std::stoi(currentNum);
						currentNum = {};
					}
					else {
						if (line[i] != ' ') {
							currentNum += line[i];
						}
					}
					break;
				case (z):
					if (line[i] != ' ') {
						currentNum += line[i];
					}
					break;
				}
			}
			pos.z = std::stoi(currentNum);
			roc.push_back({ pos });
		}
		if (line[0] == 'a' && line[1] == ' ') {
			glm::ivec3 pos;
			std::string tilename;
			TileType tileType;
			std::string currentNum = {};
			currentState cs = currentState::coords;
			currentCoord cc = currentCoord::x;
			for (int i = 2; i < line.length(); i++) {
				switch (cs) {
				case (coords):
					if (line[i] == ':') {
						cs = currentState::id;
					}
					else {
						switch (cc) {
						case (x):
							if (line[i] == ' ') {
								cc = currentCoord::y;
								pos.x = std::stoi(currentNum);
								currentNum = {};
							}
							else {
								if (line[i] != ' ') {
									currentNum += line[i];
								}
							}
							break;
						case (y):
							if (line[i] == ' ') {
								cc = currentCoord::z;
								pos.y = std::stoi(currentNum);
								currentNum = {};
							}
							else {
								if (line[i] != ' ') {
									currentNum += line[i];
								}
							}
							break;
						case (z):
							if (line[i] == ' ') {
								pos.z = std::stoi(currentNum);
								currentNum = {};
							}
							else {
								if (line[i] != ' ') {
									currentNum += line[i];
								}
							}
							break;
						}
					}
					break;
				case (id):
					if (line[i] == ':') {
						cs = currentState::col;
					}
					else {
						if (line[i] != ' ') {
							tilename += line[i];
						}
					}
					break;
				case (col):
					if (line[i] == 'c') {
						tileType = TileType::Collision;
					}
					else if (line[i] == 'w') {
						tileType = TileType::Walkable;
					}
					else if (line[i] == 'u') {
						tileType = TileType::StairsUp;
					}
					else if (line[i] == 'l') {
						tileType = TileType::StairsLeft;
					}
					else if (line[i] == 'r') {
						tileType = TileType::StairsRight;
					}
					else if (line[i] == 'd') {
						tileType = TileType::StairsDown;
					}
					break;
				}
			}
			rat.push_back({ pos,tilename,tileType });
		}
		else if (line[0] == 'g' && line[1] == ' ') {
			currentState cs = currentState::coords;
			currentCorner cc = currentCorner::br;
			int corners[4] = {};
			int y;
			std::string tilename;
			TileType tileType;
			bool isX = false;
			std::string currentNum = {};
			for (int i = 2; i < line.length(); i++) {
				switch (cs) {
				case(coords):
					switch (cc) {
					case(br):
						if (line[i] == ':') {
							cc = tl;
						}
						else {
							if (line[i] == ' ' && currentNum != std::string{}) {
								if (isX == false) {
									corners[0] = std::stoi(currentNum);
									isX = true;
								}
								else {
									corners[1] = std::stoi(currentNum);
									isX = false;
								}
								currentNum = {};
							}
							else {
								currentNum += line[i];
							}
						}
						break;
					case(tl):
						if (line[i] == ':') {
							cc = currentCorner::cy;
						}
						else {
							if (line[i] == ' ' && currentNum != std::string{}) {
								if (isX == false) {
									corners[2] = std::stoi(currentNum);
									isX = true;
								}
								else {
									corners[3] = std::stoi(currentNum);
									isX = false;
								}
								currentNum = {};
							}
							else {
								currentNum += line[i];
							}
						}
						break;
					case(currentCorner::cy):
						if (line[i] == ':') {
							cc = currentCorner::tl;
							cs = currentState::id;
						}
						else {
							if (line[i] == ' ' && currentNum != std::string{}) {
								y = std::stoi(currentNum);
								currentNum = {};
							}
							else {
								currentNum += line[i];
							}
						}
						break;
					}
					break;
				case (id):
					if (line[i] == ':') {
						cs = col;
					}
					else {
						if (line[i] != ' ') {
							tilename += line[i];
						}
					}
					break;
				case (col):
					if (line[i] == 'c') {
						tileType = TileType::Collision;
					}
					else if (line[i] == 'w') {
						tileType = TileType::Walkable;
					}
					else if (line[i] == 'u') {
						tileType = TileType::StairsUp;
					}
					else if (line[i] == 'l') {
						tileType = TileType::StairsLeft;
					}
					else if (line[i] == 'r') {
						tileType = TileType::StairsRight;
					}
					else if (line[i] == 'd') {
						tileType = TileType::StairsDown;
					}
					break;
				}
			}
			for (int x = std::min(corners[0], corners[2]); x <= std::max(corners[0], corners[2]); x++) {
				for (int z = std::min(corners[1], corners[3]); z <= std::max(corners[1], corners[3]); z++) {
					rat.push_back({ {x,y,z}, tilename, tileType });
				}
			}
		}
	}
}

LevelsExtractorComponent::LevelExtractor::~LevelExtractor()
{
}

std::vector<RawTile> LevelsExtractorComponent::LevelExtractor::getLevel() const
{
	return level;
}

std::vector<RawLevelMesh> LevelsExtractorComponent::LevelExtractor::getRlm() const
{
	return rlm;
}

std::vector<RawEventTile> LevelsExtractorComponent::LevelExtractor::getEvt() const
{
	return evt;
}

std::vector<RawEntID> LevelsExtractorComponent::LevelExtractor::getEid() const
{
	return red;
}

std::vector<RawReflectFloor> LevelsExtractorComponent::LevelExtractor::getRRf() const
{
	return rrf;
}

std::vector<RawOcced> LevelsExtractorComponent::LevelExtractor::getRoc() const
{
	return roc;
}

std::vector<RawAnimTile> LevelsExtractorComponent::LevelExtractor::getRat() const
{
	return rat;
}
