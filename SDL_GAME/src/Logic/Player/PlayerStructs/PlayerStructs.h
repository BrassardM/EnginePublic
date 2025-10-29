#pragma once
enum class PlayerDir {
	up = 0,
	down = 1,
	left = 2,
	right = 3,
	ENDOFLOOP = 4
};

struct PlayerMovement {
	bool operator[](PlayerDir pd) {
		switch (pd) {
		case PlayerDir::up:
			return up;
		case PlayerDir::down:
			return down;
		case PlayerDir::left:
			return left;
		case PlayerDir::right:
			return right;
		default:
			return false;
		}
	}
	bool up;
	bool down;
	bool right;
	bool left;
};