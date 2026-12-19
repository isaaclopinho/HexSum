/*
 * Tower.h
 *
 * Capturable tower: gives its owner one mana per king turn.
 *
 * Author: Vitor, 2015-07-12
 */

#ifndef HEXSUM_TOWER_H_
#define HEXSUM_TOWER_H_

#include <string>

#include "../GameObject.h"
#include "../Sprite.h"
#include "Hex.h"
#include "Player.h"

class Tower : public GameObject {
public:
	explicit Tower(Hex* hex);

	void Update(float dt) override;
	void Render() override;
	bool IsDead() override;
	void NotifyCollision(GameObject& other) override;
	bool Is(const std::string& type) const override;

	void BeCaptured(Player* player);

	Hex* location;
	// Not owned. nullptr while nobody has captured the tower.
	Player* owner = nullptr;

private:
	Sprite sprite;
	Sprite flag;
	bool animatingFlag = false;
};

#endif /* HEXSUM_TOWER_H_ */
