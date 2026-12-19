/*
 * ArenaState.h
 *
 *  Created on: Jun 1, 2015
 *      Author: Vitor
 */

#ifndef HEXSUM_ARENASTATE_H_
#define HEXSUM_ARENASTATE_H_

#include "../State.h"
#include "../Sprite.h"
#include "../Text.h"
#include "HexGrid.h"
#include "Unit.h"
#include "../Color.h"
#include "Player.h"
#include "TurnLogic.h"
#include "Button.h"
#include "../Timer.h"
#include "King.h"
#include "StateData.h"
#include "Tower.h"
#include "../Music.h"
#include "../Sound.h"

class ArenaState : public State {
public:
	ArenaState(int n, int m, StateData stateData);
	~ArenaState();
	void Update(float dt);
	void Render();
	void Pause();
	void Resume();
	void Setup();

	static HexGrid* grid;
	static Unit *selectedUnit;
	static Unit *selectedInfoUnit;
	static Player* player1;
	static Player* player2;
	static TurnLogic turnLogic;
	static int tipoCampo;
	static string GetPrefixo();
	static int summonSelecionado;
	static bool pause;
	static bool estadoRei;
	static bool passou;
	static bool muted;
	static bool help;
	static vector<Tower*> towers;
private:
	Music musicArena;
	Sprite bg, bg2, bg3;
	vector<Sprite> hpBar;
	vector<Sprite> cristal;
	vector<Sprite> hpBarInfo;
	Sprite timeLine;
	Sprite ampulheta;
	Sprite painel_esquerda;
	Sprite painel_direita;
	Sprite bandeira;
	Sprite bandeiraInfo;
	Sprite borda;

	Button *passButton;
	Button *attackButton;
	Button *moveButton;
	Button *spellButton;

	Button *muteButton;
	Button *helpButton;
	Button *soldierButton;
	Button *clericButton;
	Button *archerButton;
	Button *sairButton;
	vector<Text*> manas;
	Text* pauseText;
	Text* apInfo;
	Text* atkInfo;

	Text* ap;
	Text* atk;

	Timer timerAmpulheta;

	bool eventTrigger;

	string MakeText(string, int);

	void BandeiraUpdate(Unit* unit, Sprite sp);
	void UpdateTexts();
	void Win(string text);
	void MidTower(int turns);
	void RenderInformations();
	void RenderTimeLine();
	void RenderHUD();

	//Funcoes passadas como argumento de funcao para os botoes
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
