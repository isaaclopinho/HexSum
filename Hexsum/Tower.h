/*
 * Tower.h
 *
 *  Created on: Jul 12, 2015
 *      Author: Vitor
 *
 * Capturable tower: gives its owner one mana per king turn.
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
	Tower(Hex* hex);

	void Update(float dt) override;
	void Render() override;
	bool IsDead() override;
	void NotifyCollision(GameObject& other) override;
	bool Is(std::string type) override;

	void BeCaptured(Player* player);

	Hex* location;
	Player* owner;

private:
	Sprite sp;
	Sprite bandeira;
	bool animating;
};

#endif /* HEXSUM_TOWER_H_ */
