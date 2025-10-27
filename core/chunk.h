#pragma once

#include <vector>
#include <glm/glm.hpp>
#include "externals/FastNoiseLite.h"
#include <unordered_map>

struct ivec3Hash {
    size_t operator()(const glm::ivec3& v) const noexcept {
        return std::hash<int>()(v.x) ^ (std::hash<int>()(v.y) << 1) ^ (std::hash<int>()(v.z) << 2);
    }
};

bool operator==(const glm::ivec3& a, const glm::ivec3& b) {
    return a.x == b.x && a.y == b.y && a.z == b.z;
}

class Chunk{

	public:
		static constexpr int SIZE_X = 16;
		static constexpr int SIZE_Y = 32;
		static constexpr int SIZE_Z = 16;

		bool Blocks[SIZE_X][SIZE_Y][SIZE_Z];
		std::vector<glm::vec3> blocks;

		FastNoiseLite noise;

		glm::ivec3 chunkPos;

		Chunk(glm::ivec3 pos) : chunkPos(pos){
			generate();

			noise.SetNoiseType(FastNoiseLite::NoiseType_Perlin);
			noise.SetFrequency(0.05f);    
			noise.SetFractalOctaves(4);   
		}

		void generate(){

			for(int x=0; x < SIZE_X; x++){
				for(int z=0; z < SIZE_Z; z++){
					float worldX = chunkPos.x * SIZE_X + x;
            				float worldZ = chunkPos.z * SIZE_Z + z;

					float n = noise.GetNoise(worldX, worldZ);

					float height = (n + 1.0f) * 0.5f * (SIZE_Y - 1);

					for(int y=0; y < SIZE_Y; y++){
						Blocks[x][y][z] = (y < height);
					}
				}
			}

			for (int x = 0; x < SIZE_X; x++){
				for (int y = 0; y < SIZE_Y; y++){
					for (int z = 0; z < SIZE_Z; z++){
						if (!Blocks[x][y][z]) continue;

						bool isSurrounded = true;
						int dx[6] = {1,-1,0,0,0,0};
						int dy[6] = {0,0,1,-1,0,0};
						int dz[6] = {0,0,0,0,1,-1};

						for (int n=0;n<6;n++){
							int nx = x+dx[n];
							int ny = y+dy[n];
							int nz = z+dz[n];

							if(nx < 0 || nx >= SIZE_X || ny < 0 || ny >= SIZE_Y || nz < 0 || nz >= SIZE_Z || !Blocks[nx][ny][nz]){
								isSurrounded = false;
								break;
							}
						}
						if (!isSurrounded)
							blocks.emplace_back(glm::vec3(chunkPos.x * SIZE_X + x,chunkPos.y * SIZE_Y + y,chunkPos.z * SIZE_Z + z));
					}
				}
			}

		}

};
