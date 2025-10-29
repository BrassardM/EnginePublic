#include "ModelExtractor.h"
#include "../Debug/Errors/ModelLoadError/ModelLoadError.h"
#include <string>

ModelsExtractorComponent::ModelExtractor::ModelExtractor(std::string filename) : FileExtractor{ filename }, positionData{}, textureData{}, existMap{}, vertices{}, indices{}
{
    std::list<std::string> raw = read();
    //filter file
    for (std::string line : raw) {
        if (line[0] == 'v' && line[1] == ' ') {
            Position pos;
            coord coordObj = x;
            std::string readNum = {};
            for (int i = 2; i < line.length(); i++) {
                switch (coordObj) {
                case (x):
                    if (line[i] == ' ') {
                        coordObj = y;
                        pos.x = std::stof(readNum);
                        readNum = {};
                    }
                    else {
                        readNum += line[i];
                    }
                    break;
                case (y) : 
                    if (line[i] == ' ') {
                        coordObj = z;
                        pos.y = std::stof(readNum);
                        readNum = {};
                    }
                    else {
                        readNum += line[i];
                    }
                    break;
                case (z) :
                    readNum += line[i];
                    break;
                }
            }
            pos.z = std::stof(readNum);
            positionData.push_back(pos);
        }
        else if (line[0] == 'v' && line[1] == 't') {
            TextureCoords tCoords;
            texCoord texObj = t1;
            std::string readNum = {};
            for (int i = 3; i < line.length(); i++) {
                switch (texObj) {
                case (t1):
                    if (line[i] == ' ') {
                        texObj = t2;
                        tCoords.t1 = std::stof(readNum);
                        readNum = {};
                    }
                    else {
                        readNum += line[i];
                    }
                    break;
                case (t2):
                    readNum += line[i];
                    break;
                }
            }
            tCoords.t2 = std::stof(readNum);
            textureData.push_back(tCoords);
        }
        else if (line[0] == 'f') {
            int nVerts{1};
            std::string num{};
            bool tCoord = false;
            int currentPosIndex{};
            int currentTexIndex{};
            std::string vertexName{};
            std::vector<std::string> vertexList;

            for (int i = 2; i < line.length(); i++) {
                if (line[i] == ' ') {
                    currentTexIndex = std::stoi(num) - 1;
                    num = {};

                    tCoord = false;
                    if (existMap[vertexName].exists == false) {
                        existMap[vertexName].exists = true;
                        existMap[vertexName].index = ((unsigned int)vertices.size()/5u);
                        
                        Position pos = positionData[currentPosIndex];
                        TextureCoords coords = textureData[currentTexIndex];
                        vertices.push_back(pos.x);
                        vertices.push_back(pos.y);
                        vertices.push_back(pos.z);
                        vertices.push_back(coords.t1);
                        vertices.push_back(coords.t2);
                    }
                    vertexList.push_back(vertexName);
                    vertexName = {};
                }
                else if (line[i] == '/') {
                    vertexName += line[i];
                    currentPosIndex = std::stoi(num) - 1;
                    num = {};

                    tCoord = true;
                }
                else {
                    vertexName += line[i];
                    num += line[i];
                }
            }
            
            currentTexIndex = std::stoi(num) - 1;

            if (existMap[vertexName].exists == false) {
                existMap[vertexName].exists = true;
                existMap[vertexName].index = ((unsigned int)vertices.size() / 5u);

                Position pos = positionData[currentPosIndex];
                TextureCoords coords = textureData[currentTexIndex];
                vertices.push_back(pos.x);
                vertices.push_back(pos.y);
                vertices.push_back(pos.z);
                vertices.push_back(coords.t1);
                vertices.push_back(coords.t2);
            }
            vertexList.push_back(vertexName);
            if (vertexList.size() < 3) {
                throw ModelLoadError("Not Enough Vertices In Face");
            }
            for (int i = 2; i < vertexList.size(); i++) {
                indices.push_back(existMap[vertexList[0]].index);
                indices.push_back(existMap[vertexList[i-1]].index);
                indices.push_back(existMap[vertexList[i]].index);
            }
        }
    }
}

ModelsExtractorComponent::ModelExtractor::~ModelExtractor()
{
}

std::vector<float> ModelsExtractorComponent::ModelExtractor::getVertices() const
{
    return vertices;
}

std::vector<unsigned int> ModelsExtractorComponent::ModelExtractor::getIndices() const
{
    return indices;
}
