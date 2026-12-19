/*
 * ArenaState.h
 *
 *  Created on: Jun 1, 2015
 *      Author: Vitor
 *
 * The match: board, units, towers, turn order and HUD.
 * Match-wide data is static so units and buttons can reach it; it is reset
 * when an ArenaState is created and when it is destroyed.
 */

#ifndef HEXSUM_ARENASTATE_H_
#define HEXSUM_ARENASTATE_H_

#include <memory>
#include <string>
#include <vector>

#include "../Music.h"
#include "../Sprite.h"
#include "../State.h"
#include "../Text.h"
#include "../Timer.h"
#include "Button.h"
#include "HexGrid.h"
#include "Player.h"
#include "StateData.h"
#include "Tower.h"
#include "TurnLogic.h"
#include "Unit.h"

class ArenaState : public State {
public:
	ArenaState(int n, int m, StateData stateData);
	~ArenaState() override;

	void Update(float dt) override;
	void Render() override;
	void Pause() override;
	void Resume() override;
	void Setup();

	static std::string GetPrefixo();

	// Owned by the current ArenaState.
	static HexGrid* grid;
	static Player* player1;
	static Player* player2;
	// Not owned: units/towers live in the state's object array.
	static Unit* selectedUnit;
	static Unit* selectedInfoUnit;
	static std::vector<Tower*> towers;

	static TurnLogic turnLogic;
	static int tipoCampo;
	static int summonSelecionado;
	static bool pause;
	static bool estadoRei;
	static bool passou;
	static bool muted;
	static bool help;

private:
	Music musicArena;
	Sprite bg, bg2, bg3;
	std::vector<Sprite> hpBar;
	std::vector<Sprite> cristal;
	std::vector<Sprite> hpBarInfo;
	Sprite timeLine;
	Sprite ampulheta;
	Sprite painel_esquerda;
	Sprite painel_direita;
	Sprite bandeira;
	Sprite bandeiraInfo;
	Sprite borda;

	// Owned by UIArray.
	Button* passButton;
	Button* attackButton;
	Button* moveButton;
	Button* spellButton;
	Button* muteButton;
	Button* helpButton;

	// Drawn only in some HUD modes, so owned here instead of UIArray.
	std::unique_ptr<Button> soldierButton;
	std::unique_ptr<Button> clericButton;
	std::unique_ptr<Button> archerButton;
	std::unique_ptr<Button> sairButton;

	std::vector<std::unique_ptr<Text>> manas;
	std::unique_ptr<Text> pauseText;
	std::unique_ptr<Text> apInfo;
	std::unique_ptr<Text> atkInfo;
	std::unique_ptr<Text> ap;
	std::unique_ptr<Text> atk;
	std::unique_ptr<Text> turnText;

	Timer timerAmpulheta;

	bool eventTrigger;

	std::string MakeText(std::string, int);

	void UpdateTexts();
	void Win(std::string text);
	void MidTower(int turns);
	void RenderInformations();
	void RenderTimeLine();
	void RenderHUD();

	// Button callbacks.
	static void SelectedUnitAttack();
	static void PassTurn();
	static void SelectedUnitMove();
	static void SelectedUnitSpell();
	static void SelectArcher();
	static void SelectSoldier();
	static void SelectCleric();
	static void MenuButton();
	static void HelpButton();
	static void PauseButton();
	static void MuteButton();
	static void ResetState();
};

#endif /* HEXSUM_ARENASTATE_H_ */
