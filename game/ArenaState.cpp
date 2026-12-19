/*
 * ArenaState.cpp
 *
 * Author: Vitor, 2015-06-01
 */

#include "ArenaState.h"

#include "../engine/Color.h"
#include "../engine/Game.h"
#include "../engine/StillAnimation.h"
#include "Constants.h"
#include "King.h"
#include "MenuState.h"
#include "WinState.h"

HexGrid* ArenaState::grid = nullptr;
Player* ArenaState::player1 = nullptr;
Player* ArenaState::player2 = nullptr;
Unit* ArenaState::selectedUnit = nullptr;
Unit* ArenaState::inspectedUnit = nullptr;
std::vector<Tower*> ArenaState::towers;
TurnLogic ArenaState::turnLogic;
ArenaType ArenaState::arenaType = ArenaType::FOREST;
SummonManager::UnitType ArenaState::selectedSummon = SummonManager::SOLDIER;
bool ArenaState::inspectingUnit = false;
bool ArenaState::hourglassRunning = false;
bool ArenaState::paused = false;

namespace {

const SDL_Color TEXT_COLOR = Color::Make(0, 0, 0, 0);
const std::string UI = "img/ui/";

// Re-renders a text only when its content changes.
void SetTextIfChanged(Text& text, const std::string& value) {
	if (text.GetText() != value) {
		text.SetText(value);
	}
}

std::unique_ptr<Text> MakeText(int size, const std::string& content, int x, int y) {
	return std::make_unique<Text>(Constants::FONT, size, TextStyle::BLENDED, content, TEXT_COLOR, x, y);
}

} // namespace

ArenaState::ArenaState(int gridN, int gridM, const MatchSettings& settings) {
	// Start from a clean slate: the statics outlive a match.
	ResetMatchFlags();
	turnLogic.Reset();
	towers.clear();
	selectedUnit = nullptr;

	arenaType = settings.arena;
	player1 = new Player(settings.king1);
	player2 = new Player(settings.king2);

	const std::string arena = "img/arenas/" + ArenaFolder() + "/";
	topScenery.Open(arena + "top.png");
	bottomScenery.Open(arena + "bottom.png");
	background.Open(arenaType == ArenaType::CASTLE ? arena + "background.png" : "img/black_background.jpg");

	CreateHud();

	grid = new HexGrid(gridN, gridM);

	for (Player* player : { player1, player2 }) {
		int row = (player == player1) ? 6 : -6;
		King& king = CreateObject<King>(&grid->At(0, row), player, Constants::INITIAL_MANA);
		turnLogic.AddUnit(&king);
	}

	PlaceStartingTowers();
	turnLogic.PassTurnToNextUnit();

	music.Open("music/" + ArenaFolder() + ".mp3");
	music.Play(-1);
	music.SetVolume(100);
}

ArenaState::~ArenaState() {
	ResetMatchFlags();
	// Units and towers (in objects) are destroyed after this body runs;
	// their destructors only touch the static pointers, never the grid.
	turnLogic.Reset();
	towers.clear();
	selectedUnit = nullptr;
	delete grid;
	grid = nullptr;
	delete player1;
	player1 = nullptr;
	delete player2;
	player2 = nullptr;
}

void ArenaState::ResetMatchFlags() {
	inspectingUnit = false;
	hourglassRunning = false;
	paused = false;
	selectedSummon = SummonManager::SOLDIER;
	inspectedUnit = nullptr;
}

std::string ArenaState::ArenaFolder() {
	switch (arenaType) {
	case ArenaType::FOREST:
		return "forest";
	case ArenaType::ICE:
		return "ice";
	case ArenaType::CASTLE:
		return "castle";
	}
	return "forest";
}

std::string ArenaState::Label(const std::string& prefix, int value) {
	return prefix + std::to_string(value);
}

void ArenaState::CreateHud() {
	timeline.Open(UI + "timeline/timeline.png");
	hourglass = Sprite(UI + "timeline/hourglass_anim.png", 10, 0);
	leftPanel.Open(UI + "card/card_alt.png");
	leftPanel.SetFlipped(true);
	rightPanel.Open(UI + "card/card_alt.png");
	flag.Open(UI + "card/flag_red.png");
	inspectedFlag.Open(UI + "card/flag_red.png");
	inspectedFlag.SetFlipped(true);
	summonBorder.Open(UI + "portraits/border.png");
	helpScreen.Open(UI + "help/help_screen.png");
	hpBar.Open(UI + "bars/hp.png");
	manaCrystal.Open(UI + "bars/mana.png");

	const std::string buttons = UI + "buttons/";
	CreateUIElement<Button>(125, 51, buttons + "menu_button_hover.png", buttons + "menu_button.png",
	                        [] { Game::GetInstance()->ChangeState(std::make_unique<MenuState>()); });
	CreateUIElement<Button>(50, 114, buttons + "pause_button_hover.png", buttons + "pause_button.png", [this] {
		if (!showingHelp) {
			paused = !paused;
		}
	});
	muteButton = &CreateUIElement<Button>(127, 114, buttons + "sound_button_hover.png",
	                                      buttons + "sound_button.png", [this] { ToggleMute(); });
	CreateUIElement<Button>(196, 114, buttons + "help_button_hover.png", buttons + "help_button.png",
	                        [this] { ToggleHelp(); });
	closeHelpButton = std::make_unique<Button>(950, 78, buttons + "close_hover.png", buttons + "close.png",
	                                           [this] { ToggleHelp(); });

	auto act = [](Unit::Action action) {
		return [action] { ArenaState::selectedUnit->ActionIntent(action); };
	};
	CreateUIElement<Button>(559, 700, buttons + "attack_hover.png", buttons + "attack.png", act(Unit::ATTACK));
	CreateUIElement<Button>(639, 723, buttons + "pass_top_hover.png", buttons + "pass_top.png", act(Unit::PASS));
	CreateUIElement<Button>(638, 653, buttons + "move_hover.png", buttons + "move.png", act(Unit::MOVE));
	CreateUIElement<Button>(719, 700, buttons + "spell_hover.png", buttons + "spell.png", [] {
		selectedUnit->ActionIntent(Unit::SPECIAL_ABILITY);
		if (selectedUnit->Is<King>()) {
			inspectingUnit = false;
		}
	});

	auto select = [](SummonManager::UnitType type) {
		return [type] { ArenaState::selectedSummon = type; };
	};
	const std::string portraits = UI + "portraits/";
	archerButton = std::make_unique<Button>(906, 668, portraits + "archer.png", portraits + "archer.png",
	                                        select(SummonManager::ARCHER));
	soldierButton = std::make_unique<Button>(1045, 668, portraits + "soldier.png", portraits + "soldier.png",
	                                         select(SummonManager::SOLDIER));
	clericButton = std::make_unique<Button>(1177, 668, portraits + "cleric.png", portraits + "cleric.png",
	                                        select(SummonManager::CLERIC));

	apText = MakeText(26, " ", 230, 645);
	attackText = MakeText(26, " ", 230, 675);
	inspectedApText = MakeText(26, " ", 996, 645);
	inspectedAttackText = MakeText(26, " ", 996, 675);
	pausedText = MakeText(100, "Paused", 487, 330);
	turnText = MakeText(80, " ", 230, 20);
	archerCostText = MakeText(18, " ", 944, 698);
	soldierCostText = MakeText(18, " ", 1082, 698);
	clericCostText = MakeText(18, " ", 1216, 698);
	manaText = MakeText(18, " ", 154, 698);
	inspectedManaText = MakeText(18, " ", 1123, 698);
}

void ArenaState::ToggleMute() {
	muted = !muted;
	const std::string buttons = UI + "buttons/";
	if (muted) {
		music.SetVolume(0);
		muteButton->SetSprites(buttons + "mute_button_hover.png", buttons + "mute_button.png");
	} else {
		music.SetVolume(100);
		muteButton->SetSprites(buttons + "sound_button_hover.png", buttons + "sound_button.png");
	}
}

void ArenaState::ToggleHelp() {
	if (!paused) {
		showingHelp = !showingHelp;
	}
}

void ArenaState::AddTower(int q, int r) {
	Hex& hex = grid->At(q, r);
	hex.Highlight(Hex::BEIGE);
	hex.originalColor = Hex::BEIGE;
	towers.push_back(&CreateObject<Tower>(&hex));
}

void ArenaState::PlaceStartingTowers() {
	// The ring around the center starts raised and blocked.
	for (int direction = 0; direction < HexGrid::DIRECTION_COUNT; direction++) {
		Hex& hex = grid->GetNeighbor(grid->At(0, 0), direction);
		hex.SetOriginalHeight(-15);
		hex.isEmpty = false;
	}
	const int n = grid->n;
	const int m = grid->m;
	AddTower(m / 2, m / 2);
	AddTower(-m / 2, -m / 2);
	AddTower(-(n / 2 + 1), m);
	AddTower(n / 2 + 1, -m);
}

void ArenaState::SpawnMiddleTower() {
	if (middleTowerSpawned || turnLogic.currentTurn < MIDDLE_TOWER_TURN) {
		return;
	}
	middleTowerSpawned = true;
	// Lower and open the ring, then put a tower in the middle.
	for (int direction = 0; direction < HexGrid::DIRECTION_COUNT; direction++) {
		Hex& hex = grid->GetNeighbor(grid->At(0, 0), direction);
		hex.SetOriginalHeight(0);
		hex.isEmpty = true;
	}
	AddTower(0, 0);
}

void ArenaState::EndMatch(const std::string& winnerText) {
	// Replaces the whole stack: this match is destroyed next frame.
	Game::GetInstance()->ChangeState(std::make_unique<WinState>(winnerText));
}

void ArenaState::Update(float dt) {
	if (static_cast<Unit*>(player1->king)->hp <= 0) {
		EndMatch("Player 2 Wins");
	} else if (static_cast<Unit*>(player2->king)->hp <= 0) {
		EndMatch("Player 1 Wins");
	}

	// The hourglass spins for a moment after each turn ends.
	if (hourglassRunning) {
		hourglassTimer.Update(dt);
		hourglass.SetFrameTime(0.05f);
		if (hourglassTimer.Get() >= 0.6f) {
			hourglassRunning = false;
			hourglassTimer.Restart();
		}
	} else {
		hourglass.SetFrame(9);
		hourglass.SetFrameTime(0);
	}

	SpawnMiddleTower();
	UpdateTexts();
	UpdateFlags();

	flag.Update(dt);
	inspectedFlag.Update(dt);
	hourglass.Update(dt);
	clericButton->Update(dt);
	soldierButton->Update(dt);
	archerButton->Update(dt);
	closeHelpButton->Update(dt);
	UpdateObjects(dt);
	UpdateUIElements(dt);
}

void ArenaState::UpdateFlags() {
	const std::string card = UI + "card/flag_";
	if (selectedUnit != nullptr) {
		flag.Open(card + Player::ColorName(selectedUnit->owner->color) + ".png");
	}
	if (inspectedUnit != nullptr) {
		inspectedFlag.Open(card + Player::ColorName(inspectedUnit->owner->color) + ".png");
	}
}

void ArenaState::UpdateTexts() {
	if (inspectedUnit != nullptr && inspectedUnit != selectedUnit) {
		SetTextIfChanged(*inspectedApText, Label("Ap: ", inspectedUnit->maxAP));
		SetTextIfChanged(*inspectedAttackText, Label("Atk: ", inspectedUnit->attackPower));
		if (inspectedUnit->Is<King>()) {
			SetTextIfChanged(*inspectedManaText, Label("", static_cast<King*>(inspectedUnit)->mana));
		}
	}

	SetTextIfChanged(*apText, Label("Ap: ", selectedUnit->ap));
	SetTextIfChanged(*attackText, Label("Atk: ", selectedUnit->attackPower));

	const Player* owner = selectedUnit->owner;
	SetTextIfChanged(*archerCostText, Label("", SummonManager::GetManaCost(SummonManager::ARCHER, owner)));
	SetTextIfChanged(*soldierCostText, Label("", SummonManager::GetManaCost(SummonManager::SOLDIER, owner)));
	SetTextIfChanged(*clericCostText, Label("", SummonManager::GetManaCost(SummonManager::CLERIC, owner)));

	if (selectedUnit->Is<King>()) {
		SetTextIfChanged(*manaText, Label("", static_cast<King*>(selectedUnit)->mana));
	}

	int turn = turnLogic.currentTurn;
	SetTextIfChanged(*turnText, Label(turn <= 9 ? "0" : "", turn));
}

void ArenaState::Render() {
	background.Render(0, 0);
	topScenery.Render(0, 0);
	grid->Render();
	bottomScenery.Render(0, 404);

	// Units and towers in grid order, so lower rows are drawn on top.
	for (int i = 0; i < grid->Size(); i++) {
		Hex& hex = grid->At(i);
		if (hex.unit != nullptr) {
			hex.unit->Render();
		}
		if (hex.tower != nullptr) {
			hex.tower->Render();
		}
	}
	for (auto& object : objects) {
		if (object->Is<StillAnimation>()) {
			object->Render();
		}
	}

	RenderUIElements();
	RenderHud();
	RenderRightPanel();
}

void ArenaState::RenderHud() {
	RenderTimeline();

	hourglass.Render(315, 21);
	rightPanel.Render(735, 600);
	leftPanel.Render(0, 600);
	flag.Render(315, 585);
	selectedUnit->portrait.Render(70, 625);

	apText->Render();
	attackText->Render();
	turnText->Render();

	if (paused) {
		pausedText->Render();
	}
	if (showingHelp) {
		helpScreen.Render(202, 24);
		closeHelpButton->Render();
	}

	for (int i = 0; i < selectedUnit->hp; i++) {
		hpBar.Render(44, 708 - i * 13);
	}
	if (selectedUnit->Is<King>()) {
		manaCrystal.Render(147, 690);
		manaText->Render();
	}
}

void ArenaState::RenderTimeline() {
	timeline.Render(415, 45);

	// Portraits in turn order, starting with the unit playing now.
	const int count = static_cast<int>(turnLogic.units.size());
	const int slots = (count > 8) ? count + 1 : 8;
	for (int position = 0; position < count; position++) {
		Unit* unit = turnLogic.units[(turnLogic.currentIndex + position) % count];
		unit->portrait.Render(445 + position * 790 / slots, 10);
	}
}

void ArenaState::RenderRightPanel() {
	if (selectedUnit->Is<King>() && !inspectingUnit) {
		RenderSummonPanel();
	} else {
		RenderInspectedUnit();
	}
}

void ArenaState::RenderInspectedUnit() {
	if (inspectedUnit == nullptr || inspectedUnit == selectedUnit) {
		return;
	}
	inspectedFlag.Render(840, 585);
	inspectedUnit->portrait.Render(1122, 628);
	inspectedApText->Render();
	inspectedAttackText->Render();

	for (int i = 0; i < inspectedUnit->hp; i++) {
		hpBar.Render(1220, 708 - i * 13);
	}
	if (inspectedUnit->Is<King>()) {
		manaCrystal.Render(1116, 690);
		inspectedManaText->Render();
	}
}

void ArenaState::RenderSummonPanel() {
	archerButton->Render();
	clericButton->Render();
	soldierButton->Render();

	switch (selectedSummon) {
	case SummonManager::SOLDIER:
		summonBorder.Render(998, 621);
		break;
	case SummonManager::CLERIC:
		summonBorder.Render(1130, 621);
		break;
	case SummonManager::ARCHER:
		summonBorder.Render(859, 621);
		break;
	}

	manaCrystal.Render(936, 690);
	manaCrystal.Render(1074, 690);
	manaCrystal.Render(1208, 690);
	archerCostText->Render();
	soldierCostText->Render();
	clericCostText->Render();
}
