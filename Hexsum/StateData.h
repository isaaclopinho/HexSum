/*
 * StateData.h
 *
 *  Created on: 22/06/2015
 *      Author: Thiago
 *
 * Choices made in SelectState (kings and arena) passed to ArenaState.
 */

#ifndef HEXSUM_STATEDATA_H_
#define HEXSUM_STATEDATA_H_

class StateData {
public:
	enum tipoRei { RED, BLUE, GREEN, PURPLE };
	enum tipoCampo { FLORESTA, NEVE, CASTELO };

	StateData();
	void SetRei1(int rei1);
	void SetRei2(int rei2);
	void SetCampo(int campo);

	tipoRei rei1;
	tipoRei rei2;
	tipoCampo campo;
};

#endif /* HEXSUM_STATEDATA_H_ */
