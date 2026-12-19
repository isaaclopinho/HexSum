/*
 * SelectState.h
 *
 * Pre-match screen: player 1 picks a king, then player 2, then the arena.
 *
 * Author: Thiago, 2015-07-11
 */

#ifndef HEXSUM_SELECTSTATE_H_
#define HEXSUM_SELECTSTATE_H_

#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "../engine/Geometry.h"
#include "../engine/Sprite.h"
#include "../engine/State.h"
#include "../engine/Text.h"
#include "Image.h"
#include "MatchSettings.h"
#include "Player.h"

class SelectState : public State {
public:
	SelectState();

	void Update(float dt) override;
	void Render() override;

private:
	enum Step {
		PICK_KING_1,
		PICK_KING_2,
		PICK_ARENA
	};

	struct KingStatue {
		Player::Color color;
		Sprite statue;   // not chosen
		Sprite colored;  // chosen
		float x;
		Rect box;        // clickable area
	};

	struct ArenaMarker {
		std::optional<ArenaType> arena;  // empty: arena not available
		Sprite sprite;
		Rect box;
	};

	void AddKing(Player::Color color, float x, float y, bool clickRightHalf);
	void AddMarker(std::optional<ArenaType> arena, float x, float y);
	void HandleClick();
	void OpenCurtains(float speed);
	// "Select" button: confirms the current step.
	void Confirm();
	bool IsChosen(Player::Color color) const;

	Sprite background;
	Image curtains;
	Image curtainLeft;
	Image curtainRight;
	Image shadowTop;
	Image shadowBottom;
	std::vector<KingStatue> kings;
	std::vector<ArenaMarker> markers;
	std::unique_ptr<Text> forestName;
	std::unique_ptr<Text> iceName;
	std::unique_ptr<Text> castleName;

	Step step = PICK_KING_1;
	std::optional<Player::Color> king1;
	std::optional<Player::Color> king2;
	std::optional<ArenaType> arena;
};

#endif /* HEXSUM_SELECTSTATE_H_ */
