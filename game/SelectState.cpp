/*
 * SelectState.cpp
 *
 * Author: Thiago, 2015-07-11
 */

#include "SelectState.h"

#include "../engine/Color.h"
#include "../engine/Game.h"
#include "../engine/InputManager.h"
#include "ArenaState.h"
#include "../engine/Button.h"
#include "Constants.h"

namespace {

const std::string SELECT = "img/select/";
constexpr float CURTAIN_SPEED = 180;  // pixels per second
// A chosen king is drawn this many pixels higher.
constexpr float CHOSEN_KING_OFFSET = 22;

std::unique_ptr<Text> MakeArenaName(const std::string& name) {
	auto text = std::make_unique<Text>(Constants::FONT, 26, TextStyle::BLENDED, name, Color::Make(0, 0, 0, 0), 0, 0);
	text->SetPos(640, 200, true, false);
	return text;
}

} // namespace

SelectState::SelectState()
	: background(SELECT + "background.png", 1, 0),
	  curtains(640, 384, SELECT + "curtains.png"),
	  curtainLeft(305, 384, SELECT + "curtain_left.png"),
	  curtainRight(975, 384, SELECT + "curtain_right.png"),
	  shadowTop(640, 384, SELECT + "shadow_top.png"),
	  shadowBottom(640, 384, SELECT + "shadow_bottom.png") {
	AddKing(Player::BLUE, 183, 210, false);
	AddKing(Player::GREEN, 337, 365, false);
	AddKing(Player::PURPLE, 725, 365, true);
	AddKing(Player::RED, 879, 210, true);

	AddMarker(ArenaType::ICE, 385, 218);
	AddMarker(ArenaType::FOREST, 540, 90);
	AddMarker(std::nullopt, 692, 125);
	AddMarker(ArenaType::CASTLE, 761, 233);

	iceName = MakeArenaName("CRAZY FREEZING");
	forestName = MakeArenaName("ENCHANTED FOREST");
	castleName = MakeArenaName("DIES IRAE");

	Button& selectButton = CreateUIElement<Button>(730, 670, "img/ui/buttons/select_hover.png",
	                                               "img/ui/buttons/select.png", [this] { Confirm(); });
	selectButton.SetScale(0.5f);
}

void SelectState::AddKing(Player::Color color, float x, float y, bool clickRightHalf) {
	const std::string name = Player::ColorName(color);
	KingStatue king{ color, Sprite(SELECT + "king_statue_" + name + ".png", 1, 0),
	                 Sprite(SELECT + "king_" + name + ".png", 1, 0), x, Rect() };
	// Only the half of the image with the statue itself is clickable.
	float halfWidth = king.statue.GetWidth() / 2;
	king.box = Rect(clickRightHalf ? x + halfWidth : x, y, halfWidth, king.statue.GetHeight());
	kings.push_back(king);
}

void SelectState::AddMarker(std::optional<ArenaType> arenaType, float x, float y) {
	Sprite sprite(SELECT + (arenaType ? "map_marker_on.png" : "map_marker_off.png"), 1, 0);
	markers.push_back(ArenaMarker{ arenaType, sprite, Rect(x, y, sprite.GetWidth(), sprite.GetHeight()) });
}

void SelectState::Update(float dt) {
	if (InputManager::GetInstance().KeyPress(ESCAPE_KEY)) {
		popRequested = true;
	}
	OpenCurtains(CURTAIN_SPEED * dt);
	HandleClick();
	UpdateUIElements(dt);
}

void SelectState::OpenCurtains(float speed) {
	if (curtainLeft.GetX() > -curtainLeft.GetWidth()) {
		curtainLeft.SetPos(curtainLeft.GetX() - speed, curtainLeft.GetY());
		curtainRight.SetPos(curtainRight.GetX() + speed, curtainLeft.GetY());
	}
}

void SelectState::HandleClick() {
	const InputManager& input = InputManager::GetInstance();
	if (!input.IsMouseDown(LEFT_MOUSE_BUTTON)) {
		return;
	}
	float mouseX = static_cast<float>(input.GetMouseX());
	float mouseY = static_cast<float>(input.GetMouseY());

	if (step == PICK_ARENA) {
		for (const ArenaMarker& marker : markers) {
			if (marker.arena && marker.box.Contains(mouseX, mouseY)) {
				arena = marker.arena;
				break;
			}
		}
		return;
	}

	for (const KingStatue& king : kings) {
		if (!king.box.Contains(mouseX, mouseY)) {
			continue;
		}
		if (step == PICK_KING_1) {
			king1 = king.color;
		} else if (king1 != king.color) {
			king2 = king.color;
		}
		break;
	}
}

void SelectState::Confirm() {
	if (step == PICK_KING_1 && king1) {
		step = PICK_KING_2;
	} else if (step == PICK_KING_2 && king2) {
		step = PICK_ARENA;
	} else if (step == PICK_ARENA && arena) {
		MatchSettings settings;
		settings.king1 = *king1;
		settings.king2 = *king2;
		settings.arena = *arena;
		// The match replaces menu and selection (it never returns to them).
		Game::GetInstance()->ChangeState(std::make_unique<ArenaState>(8, 6, settings));
	}
}

bool SelectState::IsChosen(Player::Color color) const {
	return king1 == color || king2 == color;
}

void SelectState::Render() {
	background.Render(0, 0);

	for (KingStatue& king : kings) {
		if (IsChosen(king.color)) {
			king.colored.Render(king.x, king.box.y - CHOSEN_KING_OFFSET);
		} else {
			king.statue.Render(king.x, king.box.y);
		}
	}
	for (ArenaMarker& marker : markers) {
		marker.sprite.Render(marker.box.x, marker.box.y);
	}

	if (arena == ArenaType::ICE) {
		iceName->Render();
	} else if (arena == ArenaType::FOREST) {
		forestName->Render();
	} else if (arena == ArenaType::CASTLE) {
		castleName->Render();
	}

	if (step == PICK_ARENA) {
		shadowBottom.Render();
	} else {
		shadowTop.Render();
	}

	RenderUIElements();
	curtainLeft.Render();
	curtainRight.Render();
	curtains.Render();
}
