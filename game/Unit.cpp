/*
 * Unit.cpp
 *
 * Author: Vitor, 2015-06-02
 */

#include "Unit.h"

#include <cmath>

#include "../engine/Game.h"
#include "../engine/InputManager.h"
#include "../engine/StillAnimation.h"
#include "ArenaState.h"
#include "Constants.h"
#include "Tower.h"

namespace {

// Speeds in pixels per second (the game was tuned at 30 frames per second).
constexpr float HEX_RISE_SPEED = 45;
constexpr float HEX_RAISED_HEIGHT = -15;
constexpr float MOVE_SPEED = 60;
constexpr float ARRIVAL_DISTANCE = 5;
constexpr int ATTACK_AP_COST = 2;
// Ranged units reach hexes 2 to 4 steps away.
constexpr int RANGED_MIN_DISTANCE = 2;
constexpr int RANGED_MAX_DISTANCE = 4;

} // namespace

Unit::Unit(Hex* hex, Player* player)
	: location(hex), owner(player),
	  moveSound("sounds/cleric/walk.ogg"),
	  attackSound("sounds/king/attack.ogg"),
	  damageSound("sounds/general/hit_3.ogg") {
	location->isEmpty = false;
	location->unit = this;
	location->Highlight(Constants::TeamHexColor(owner->color));
	box = Rect(location->center.x, location->center.y, 0, 0);
}

Unit::~Unit() {
	// Do not leave the HUD or the turn order pointing at a deleted unit.
	if (ArenaState::inspectedUnit == this) {
		ArenaState::inspectedUnit = nullptr;
	}
	if (ArenaState::selectedUnit == this) {
		ArenaState::selectedUnit = nullptr;
	}
	ArenaState::turnLogic.RemoveUnit(this);
}

void Unit::LoadSprites(const std::string& unitName, float attackFrameTime, const std::string& castFile) {
	const std::string color = Player::ColorName(owner->color);
	const std::string folder = "img/units/" + unitName + "/" + color + "/";
	idleSprite = Sprite(folder + "idle.png", 37, 0.06f);
	walkSprite = Sprite(folder + "walk.png", 37, 0.03f);
	attackSprite = Sprite(folder + "attack.png", 37, attackFrameTime);
	castSprite = Sprite(folder + castFile, 37, 0.03f);
	damageSprite = Sprite(folder + "damage.png", 37, 0.03f);
	portrait = Sprite("img/ui/portraits/" + unitName + "_" + color + ".png", 1, 0);
	currentSprite = idleSprite;
}

void Unit::SetAnimation(Animation animation) {
	animating = true;
	currentAnimation = animation;
	switch (animation) {
	case ATTACKING:
		attackSound.Play();
		currentSprite = attackSprite;
		break;
	case CASTING:
		currentSprite = castSprite;
		break;
	case DAMAGE:
		currentSprite = damageSprite;
		damageSound.Play();
		break;
	case MOVING:
		moveSound.Play();
		currentSprite = walkSprite;
		currentSprite.SetFrame(walkStartFrame);
		break;
	case RESTING:
		break;
	}
}

void Unit::BeginTurnSetup() {
	highlightedHexes.clear();
	endTurnPending = false;
	firstAction = true;
	rising = true;
	sinking = false;
	ap = maxAP;
}

void Unit::ActionIntent(Action action) {
	if (ArenaState::paused) {
		return;
	}
	bool busy = moveDestination != nullptr || animating;
	if ((busy && action != PASS) || rising) {
		return;
	}
	StartAction();
	switch (action) {
	case MOVE:
		ShowMoveRange();
		break;
	case ATTACK:
		ShowAttackRange();
		break;
	case PASS:
		TakeAction(PASS, nullptr);
		break;
	case SPECIAL_ABILITY:
		PrepareSpecialAbility();
		break;
	}
}

void Unit::TakeAction(Action action, Hex* hex) {
	if (ArenaState::paused) {
		return;
	}
	if (hex != nullptr) {
		if (hex->center.x > location->center.x) {
			facingRight = true;
		} else if (hex->center.x < location->center.x) {
			facingRight = false;
		}
	}

	switch (action) {
	case MOVE:
		if (hex != nullptr && ap >= 1) {
			if (hex->isEmpty) {
				ap -= MoveTo(hex);
			} else if (hex->isTower) {
				CaptureTower(hex);
				ap--;
			}
		}
		break;
	case ATTACK:
		if (hex != nullptr && hex->unit != nullptr && ap >= ATTACK_AP_COST) {
			AttackUnit(static_cast<Unit*>(hex->unit));
			ap -= ATTACK_AP_COST;
		}
		break;
	case PASS:
		sinking = true;
		ap = 0;
		break;
	case SPECIAL_ABILITY:
		if (ap >= specialAbilityCost) {
			PerformSpecialAbility(hex);
			ap -= specialAbilityCost;
		}
		break;
	}

	StartAction();
	if (action != PASS) {
		for (int i = 0; i < ArenaState::grid->Size(); i++) {
			Hex& gridHex = ArenaState::grid->At(i);
			gridHex.height = gridHex.originalHeight;
		}
	}
	if (ap <= 0) {
		if (moveDestination == nullptr && !animating) {
			EndTurn();
		} else {
			endTurnPending = true;
		}
	}
}

void Unit::StartAction() {
	if (!sinking && firstAction) {
		sinking = true;
	}
	firstAction = false;
	ArenaState::grid->UnhighlightAll();
	for (Unit* unit : ArenaState::turnLogic.units) {
		unit->location->Highlight(Constants::TeamHexColor(unit->owner->color));
	}
}

void Unit::EndTurn() {
	ArenaState::inspectedUnit = nullptr;
	ArenaState::inspectingUnit = false;
	ArenaState::hourglassRunning = true;
	if (ArenaState::selectedUnit == this) {
		ArenaState::turnLogic.PassTurnToNextUnit();
	}
}

void Unit::ShowMoveRange() {
	// Breadth-first search over empty hexes, up to ap steps away.
	moveParents.clear();
	std::unordered_map<Hex*, int> distance = { { location, 0 } };
	std::deque<Hex*> frontier = { location };
	while (!frontier.empty()) {
		Hex* current = frontier.front();
		frontier.pop_front();
		if (distance[current] >= ap) {
			continue;
		}
		for (int direction = 0; direction < HexGrid::DIRECTION_COUNT; direction++) {
			Hex* next = &ArenaState::grid->GetNeighbor(*current, direction);
			if (!next->isEmpty || distance.count(next)) {
				continue;
			}
			distance[next] = distance[current] + 1;
			moveParents[next] = current;
			frontier.push_back(next);
			next->Highlight(Constants::MOVE_RANGE);
			highlightedHexes.push_back(next);
		}
	}

	// Towers can only be captured from an adjacent hex.
	for (int direction = 0; direction < HexGrid::DIRECTION_COUNT; direction++) {
		Hex& neighbor = ArenaState::grid->GetNeighbor(*location, direction);
		if (neighbor.isTower) {
			// Towers not owned by this team can be captured.
			const Player* towerOwner = static_cast<Tower*>(neighbor.tower)->owner;
			if (towerOwner == nullptr || towerOwner->color != owner->color) {
				neighbor.Highlight(Constants::TeamHexColor(owner->color));
				highlightedHexes.push_back(&neighbor);
			}
		}
	}
}

void Unit::TryHighlightTarget(Hex& hex) {
	if (hex.unit == nullptr) {
		return;
	}
	if (static_cast<Unit*>(hex.unit)->owner->color != owner->color) {
		hex.Highlight(Constants::ATTACK_UNIT);
		highlightedHexes.push_back(&hex);
	}
}

void Unit::ShowAttackRange() {
	for (int direction = 0; direction < HexGrid::DIRECTION_COUNT; direction++) {
		Hex* hex = &ArenaState::grid->GetNeighbor(*location, direction);

		if (attackType == MELEE) {
			if (hex->isEmpty) {
				hex->Highlight(Constants::ATTACK_RANGE);
			} else {
				TryHighlightTarget(*hex);
			}
			continue;
		}

		// Ranged: shoots in a straight line, blocked by the first occupied hex
		// (including the adjacent one, which is out of range).
		bool blocked = !hex->isEmpty;
		for (int distance = RANGED_MIN_DISTANCE; distance <= RANGED_MAX_DISTANCE && !blocked; distance++) {
			hex = &ArenaState::grid->GetNeighbor(*hex, direction);
			if (hex->isEmpty) {
				hex->Highlight(Constants::ATTACK_RANGE);
			} else {
				TryHighlightTarget(*hex);
				blocked = true;
			}
		}
	}
}

int Unit::MoveTo(Hex* destination) {
	if (moveParents.count(destination) == 0) {
		return 0;
	}
	// Rebuild the path backwards from the destination.
	movePath.clear();
	for (Hex* hex = destination; hex != location; hex = moveParents[hex]) {
		movePath.push_front(hex);
	}
	int steps = static_cast<int>(movePath.size());

	SetAnimation(MOVING);
	moveDestination = movePath.front();
	movePath.pop_front();
	if (moveDestination->center.x != location->center.x) {
		facingRight = moveDestination->center.x > location->center.x;
	}
	currentSprite.SetFlipped(facingRight);

	// The unit occupies its destination from the start of the walk.
	location->unit = nullptr;
	location->isEmpty = true;
	location = destination;
	location->isEmpty = false;
	location->unit = this;
	moveParents.clear();
	return steps;
}

void Unit::MoveTowardHex(const Hex* hex, float dt) {
	Point start(box.x + currentSprite.GetWidth() / 2,
	            box.y + currentSprite.GetHeight() / 2 + currentSprite.GetHeight() / 2);
	float distance = Point::Distance(start, hex->center);

	box.x += MOVE_SPEED * dt * (hex->center.x - start.x) / distance;
	box.y += MOVE_SPEED * dt * (hex->center.y - start.y) / distance;

	if (distance > ARRIVAL_DISTANCE) {
		return;
	}
	if (!movePath.empty()) {
		// Next step of the path.
		Hex* previous = moveDestination;
		moveDestination = movePath.front();
		movePath.pop_front();
		if (moveDestination->center.x != previous->center.x) {
			facingRight = moveDestination->center.x > previous->center.x;
		}
		return;
	}
	moveDestination = nullptr;
	if (endTurnPending) {
		EndTurn();
	}
}

void Unit::AttackUnit(Unit* target) {
	facingRight = target->box.x > box.x;
	target->facingRight = !facingRight;
	SetAnimation(ATTACKING);
	target->ReceiveDamage(attackPower);
}

void Unit::ReceiveDamage(int damage) {
	SetAnimation(DAMAGE);
	if (hasDivineShield) {
		hp -= damage - 1;
		hasDivineShield = false;
	} else {
		hp -= damage;
	}
	if (hp <= 0) {
		ArenaState::turnLogic.RemoveUnit(this);
		location->isEmpty = true;
	}
}

void Unit::CaptureTower(Hex* hex) {
	Sound("sounds/king/horn.ogg").Play();
	static_cast<Tower*>(hex->tower)->BeCaptured(owner);
}

void Unit::PrepareSpecialAbility() {
}

void Unit::PerformSpecialAbility(Hex* /*hex*/) {
}

void Unit::ForEachClickedHex(const std::function<void(Hex&)>& onHexClicked) {
	const InputManager& input = InputManager::GetInstance();
	if (!input.MousePress(LEFT_MOUSE_BUTTON)) {
		return;
	}
	float mouseX = static_cast<float>(input.GetMouseX());
	float mouseY = static_cast<float>(input.GetMouseY());
	// Index loop: callbacks may run actions that add highlighted hexes.
	for (size_t i = 0; i < highlightedHexes.size(); i++) {
		Hex& hex = *highlightedHexes[i];
		if (hex.box.Contains(mouseX, mouseY)) {
			onHexClicked(hex);
		}
	}
}

void Unit::Update(float dt) {
	const InputManager& input = InputManager::GetInstance();

	// Finish the current animation.
	if (animating) {
		bool finished = (currentAnimation == MOVING) ? moveDestination == nullptr : currentSprite.IsOnLastFrame();
		if (finished) {
			if (currentAnimation == MOVING) {
				moveSound.Stop();
			}
			animating = false;
			currentSprite = idleSprite;
			if (endTurnPending) {
				EndTurn();
			}
		}
	}
	currentSprite.SetFlipped(facingRight);
	currentSprite.Update(dt);

	if (sinking) {
		location->height += HEX_RISE_SPEED * dt;
		if (location->height >= 0) {
			sinking = false;
			location->height = 0;
		}
	}

	if (ArenaState::selectedUnit == this) {
		if (rising) {
			location->height -= HEX_RISE_SPEED * dt;
			if (location->height <= HEX_RAISED_HEIGHT) {
				rising = false;
				location->height = HEX_RAISED_HEIGHT;
			}
		}
		if (input.KeyPress(SDLK_X)) {
			ActionIntent(MOVE);
		}
		if (input.KeyPress(SDLK_C)) {
			ActionIntent(ATTACK);
		}
		if (input.KeyPress(SDLK_Z)) {
			ActionIntent(PASS);
		}
		ForEachClickedHex([this](Hex& hex) {
			switch (hex.color) {
			case Constants::MOVE_RANGE:
			case Hex::RED:
			case Hex::BLUE:
			case Hex::GREEN:
			case Hex::PURPLE:
				// Team-colored hexes in range are capturable towers.
				TakeAction(MOVE, &hex);
				break;
			case Constants::ATTACK_UNIT:
				TakeAction(ATTACK, &hex);
				break;
			default:
				break;
			}
		});
	}

	if (moveDestination != nullptr) {
		MoveTowardHex(moveDestination, dt);
	} else {
		box.x = location->center.x - currentSprite.GetWidth() / 2;
		box.y = location->center.y - currentSprite.GetHeight() + location->height;
	}

	// Clicking another unit shows its information in the HUD.
	if (input.MousePress(LEFT_MOUSE_BUTTON) && ArenaState::selectedUnit != this && !animating &&
	    location->box.Contains(static_cast<float>(input.GetMouseX()), static_cast<float>(input.GetMouseY()))) {
		ArenaState::inspectedUnit = this;
		ArenaState::inspectingUnit = true;
	}

	// Removed once the damage animation has finished.
	if (hp <= 0 && !animating && !destroyed) {
		Die();
	}
}

void Unit::Render() {
	currentSprite.Render(box.x, box.y);
}

void Unit::Die() {
	// Another unit may already stand on this hex (it was freed when hp
	// reached 0); only clear it if it is still ours.
	if (location->unit == this) {
		location->unit = nullptr;
		location->Unhighlight();
	}
	Game::GetInstance()->GetCurrentState().CreateObject<StillAnimation>(
		location->box.x + 23, location->box.y - 25, 0, Sprite("img/effects/death.png", 37, 0.03f), 1, true);
	Destroy();
}
