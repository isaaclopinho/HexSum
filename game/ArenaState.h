/*
 * ArenaState.h
 *
 * The match: board, units, towers, turn order and HUD.
 * Match-wide data is static so units and buttons can reach it; it is reset
 * when an ArenaState is created and when it is destroyed.
 *
 * Author: Vitor, 2015-06-01
 */

#ifndef HEXSUM_ARENASTATE_H_
#define HEXSUM_ARENASTATE_H_

#include <memory>
#include <string>
#include <vector>

#include "../engine/Music.h"
#include "../engine/Sprite.h"
#include "../engine/State.h"
#include "../engine/Text.h"
#include "../engine/Timer.h"
#include "../engine/Button.h"
#include "HexGrid.h"
#include "MatchSettings.h"
#include "Player.h"
#include "SummonManager.h"
#include "Tower.h"
#include "TurnLogic.h"
#include "Unit.h"

class ArenaState : public State {
public:
	ArenaState(int gridN, int gridM, const MatchSettings& settings);
	~ArenaState() override;

	void Update(float dt) override;
	void Render() override;

	// Asset folder of the current arena: "forest", "ice" or "castle".
	static std::string ArenaFolder();

	// Owned by the current ArenaState.
	static HexGrid* grid;
	static Player* player1;
	static Player* player2;
	// Not owned: units and towers live in the state's object list.
	static Unit* selectedUnit;   // the unit playing now
	static Unit* inspectedUnit;  // unit whose info is shown in the right panel
	static std::vector<Tower*> towers;
	static TurnLogic turnLogic;

	static ArenaType arenaType;
	static SummonManager::UnitType selectedSummon;
	// While the king plays: true = right panel shows inspectedUnit,
	// false = it shows the summon options.
	static bool inspectingUnit;
	static bool hourglassRunning;
	static bool paused;

private:
	static constexpr int MIDDLE_TOWER_TURN = 25;

	static void ResetMatchFlags();
	static std::string Label(const std::string& prefix, int value);

	void CreateHud();
	void ToggleMute();
	void ToggleHelp();
	void AddTower(int q, int r);
	void PlaceStartingTowers();
	void SpawnMiddleTower();
	void EndMatch(const std::string& winnerText);
	void UpdateFlags();
	void UpdateTexts();
	void RenderHud();
	void RenderTimeline();
	void RenderInspectedUnit();
	void RenderSummonPanel();
	void RenderRightPanel();

	Music music;
	Sprite background;
	Sprite topScenery;
	Sprite bottomScenery;
	Sprite timeline;
	Sprite hourglass;
	Sprite leftPanel;
	Sprite rightPanel;
	Sprite flag;
	Sprite inspectedFlag;
	Sprite summonBorder;
	Sprite helpScreen;
	Sprite hpBar;
	Sprite manaCrystal;

	// Owned by uiElements.
	Button* muteButton = nullptr;

	// Drawn only in some HUD modes, so owned here instead of uiElements.
	std::unique_ptr<Button> soldierButton;
	std::unique_ptr<Button> clericButton;
	std::unique_ptr<Button> archerButton;
	std::unique_ptr<Button> closeHelpButton;

	std::unique_ptr<Text> apText;
	std::unique_ptr<Text> attackText;
	std::unique_ptr<Text> inspectedApText;
	std::unique_ptr<Text> inspectedAttackText;
	std::unique_ptr<Text> pausedText;
	std::unique_ptr<Text> turnText;
	std::unique_ptr<Text> archerCostText;
	std::unique_ptr<Text> soldierCostText;
	std::unique_ptr<Text> clericCostText;
	std::unique_ptr<Text> manaText;
	std::unique_ptr<Text> inspectedManaText;

	Timer hourglassTimer;
	bool middleTowerSpawned = false;
	bool muted = false;
	bool showingHelp = false;
};

#endif /* HEXSUM_ARENASTATE_H_ */
