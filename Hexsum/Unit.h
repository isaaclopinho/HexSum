/*
 * Unit.h
 *
 *  Created on: Jun 2, 2015
 *      Author: Vitor
 *
 * Base class for every piece on the board (king, soldier, archer, cleric).
 */

#ifndef HEXSUM_UNIT_H_
#define HEXSUM_UNIT_H_

#include <string>
#include <vector>

#include "../GameObject.h"
#include "../Sound.h"
#include "../Sprite.h"
#include "Hex.h"
#include "Player.h"

class Unit : public GameObject {
public:
	enum UnitState {
		IDLE,
		SELECTED
	};
	enum UnitType {
		MELEE,
		RANGED
	};
	enum Action {
		MOVE,
		ATTACK,
		PASS,
		SPECIAL_ABILITY
	};
	enum AnimationType {
		RESTING,
		MOVING,
		ATTACKING,
		CASTING,
		DAMAGE
	};

	Unit(Hex* hex, Player* player);
	~Unit() override;

	void Update(float dt) override;
	void Render() override;
	bool IsDead() override;
	void NotifyCollision(GameObject& other) override;
	bool Is(std::string type) override = 0;

	void MoveTo(Hex* hex);
	void EndTurn();
	virtual void BeginTurnSetup();
	void ShowMovimentRange();
	void ShowAttackRange();
	void ActionIntent(Action action);
	void ActionSetup();
	void TakeAction(Action action, Hex* hex);
	void MoveTowardHex(Hex* hex);
	virtual void SetAnimacao(AnimationType animationType);
	void AttackUnit(Unit* unit);
	void ReceiveDamage(int damage);
	virtual void PrepareSpecialAbility();
	virtual void PerformSpecialAbility(Hex* hex);
	void CaptureTower(Hex* hex);
	std::string GetUnitName();

	Hex* location;
	UnitState state;
	Player* owner;
	AnimationType actualAnimation;
	Sprite spAtual;
	UnitType type;
	int hp, ap, atk, maxAP;
	int specialAbilityCost;
	std::vector<Hex*> highlightedHexs;
	bool highlightUnit;
	bool unHighlightUnit;
	bool firstAction;
	bool endTurnFlag;
	Hex* moveDestination;
	bool animating;
	bool facingRight;
	bool hasDivineShield;

	Sprite card;
	Sprite sprite_idle;
	Sprite sprite_attacking;
	Sprite sprite_walking;
	Sprite sprite_casting;
	Sprite sprite_damage;

private:
	Sound sound_move;
	Sound sound_attack;
	Sound sound_damage;
	Sound sound_death;
};

#endif /* HEXSUM_UNIT_H_ */
