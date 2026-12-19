/*
 * Unit.h
 *
 * Base class for every piece on the board (king, soldier, archer, cleric).
 *
 * Author: Vitor, 2015-06-02
 */

#ifndef HEXSUM_UNIT_H_
#define HEXSUM_UNIT_H_

#include <deque>
#include <functional>
#include <string>
#include <unordered_map>
#include <vector>

#include "../engine/GameObject.h"
#include "../engine/Sound.h"
#include "../engine/Sprite.h"
#include "Hex.h"
#include "Player.h"

class Unit : public GameObject {
public:
	enum AttackType {
		MELEE,
		RANGED
	};
	enum Action {
		MOVE,
		ATTACK,
		PASS,
		SPECIAL_ABILITY
	};
	enum Animation {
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

	virtual void BeginTurnSetup();
	// Shows the options of an action (e.g. move range); PASS acts at once.
	void ActionIntent(Action action);
	void TakeAction(Action action, Hex* hex);
	void ReceiveDamage(int damage);

	Hex* location;
	Player* owner;
	int hp = 0;
	int ap = 0;
	int maxAP = 0;
	int attackPower = 0;
	bool hasDivineShield = false;
	Sprite portrait;

protected:
	// Loads img/units/<unitName>/<team color>/... and the portrait.
	// castFile: sheet used for the cast animation ("cast.png" or "attack.png").
	void LoadSprites(const std::string& unitName, float attackFrameTime, const std::string& castFile);
	void SetAnimation(Animation animation);
	// Clears action highlights; the first action of a turn also lowers the hex.
	void StartAction();
	void EndTurn();
	virtual void PrepareSpecialAbility();
	virtual void PerformSpecialAbility(Hex* hex);
	// Calls onHexClicked for each highlighted hex under a mouse click.
	void ForEachClickedHex(const std::function<void(Hex&)>& onHexClicked);

	AttackType attackType = MELEE;
	int specialAbilityCost = 0;
	// First frame of the walk animation.
	int walkStartFrame = 0;
	std::vector<Hex*> highlightedHexes;
	bool animating = false;
	bool facingRight = false;

	Sound moveSound;
	Sound attackSound;
	Sound damageSound;

private:
	// Highlights every hex reachable with the AP left (1 AP per step).
	void ShowMoveRange();
	void ShowAttackRange();
	void TryHighlightTarget(Hex& hex);
	// Walks to destination along the path found by ShowMoveRange.
	// Returns the number of steps, or 0 if the hex is not reachable.
	int MoveTo(Hex* destination);
	void MoveTowardHex(const Hex* hex, float dt);
	// Leaves the board with a death animation.
	void Die();
	void AttackUnit(Unit* target);
	void CaptureTower(Hex* hex);

	Animation currentAnimation = RESTING;
	Sprite currentSprite;
	Sprite idleSprite;
	Sprite walkSprite;
	Sprite attackSprite;
	Sprite castSprite;
	Sprite damageSprite;

	// The unit's hex rises when its turn starts and sinks after its first action.
	bool rising = true;
	bool sinking = false;
	bool firstAction = false;
	bool endTurnPending = false;
	// Hex the unit is walking to now, and the hexes after it.
	Hex* moveDestination = nullptr;
	std::deque<Hex*> movePath;
	// Result of the last ShowMoveRange: reachable hex -> previous hex on
	// the shortest path from location.
	std::unordered_map<Hex*, Hex*> moveParents;
};

#endif /* HEXSUM_UNIT_H_ */
