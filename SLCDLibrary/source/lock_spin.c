#include "lock.h"



// initializes lock struct
void l_init(lock_t* l) {
	l->taken = 0;
};


// acquires lock or blocks the process if lock is unavailable
//@param l pointer to lock to be grabbed
void l_lock(lock_t* l){

	//disable interrupts for atomicity
	NVIC_DisableIRQ(PIT_IRQn);

	while (l->taken){
			NVIC_EnableIRQ(PIT_IRQn);
			// when waiting, allow interrupts before waiting
			// constantly check before
			while(l->taken);
			NVIC_DisableIRQ(PIT_IRQn);
	}

	l->taken = 1;
	NVIC_EnableIRQ(PIT_IRQn);
};


// unlock the process and alert the first process waiting for the lock
void l_unlock(lock_t* l){
	NVIC_DisableIRQ(PIT_IRQn);
	l -> taken = 0;
	NVIC_EnableIRQ(PIT_IRQn);
};
