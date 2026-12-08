#include "SpiderLeg.cpp"

#define Knee_Up_Base 60
#define Knee_Down_Base 45
#define HipF_Base -20
#define HipM_Base 0
#define HipB_Base 20
#define Ankle_Base 45

// Which way is "forward": +1 or -1.
// Test 'f' first. If 'f' makes the spider walk BACKWARD, change this to -1.
// That one change fixes f, b, l and r together, because a turn is built from
// "right legs step forward while left legs step backward".
#define Walk_Dir 1

// How far (degrees) each hip swings away from its base angle in one step.
// Bigger = longer walking steps / more rotation per turning step.
// 20 is the value the original MoveForward used.
#define Hip_Step  (Walk_Dir * 20)
#define Turn_Step (Walk_Dir * 20)

class Spider {
	typedef enum{
		LEG_RF,
		LEG_RM,
		LEG_RB,
		LEG_LF,
		LEG_LM,
		LEG_LB,
		LEG_NUM
	} LEG_ID;

	typedef enum{
		TRIPOD1,    //RF LM RB
		TRIPOD2,	//LF RM LB
		TRIPOD_NUM
	} TRIPOD_ID;

	typedef enum{
		FWD,		// last step was a forward step
		BACK,		// last step was a backward step
		LEFT,		// last step was a left turn step
		RIGHT,		// last step was a right turn step
		NEUTRAL		// all hips are at their base angles
	} DIR;

	SpiderLeg *m_szLeg[LEG_NUM];

	TRIPOD_ID lastStep;
	DIR lastDir;
	MMap* _mmio;

public:

	Spider()
	{
		_mmio = new MMap();
		int szMotorID[] = {
			/* LEG_RF */ 0, 1, 2,
			/* LEG_RM */ 3, 4, 5,
			/* LEG_RB */ 6, 7, 8,
			/* LEG_LF */ 9, 10, 11,
			/* LEG_LM */ 12, 13, 14,
			/* LEG_LB */ 15, 16, 17};

		for (int i = 0; i < LEG_NUM; i++)
		{
			// Reverse the angles on all of the RHS motors
			m_szLeg[i] = new SpiderLeg(_mmio, szMotorID[i * 3], szMotorID[i * 3 + 1], szMotorID[i * 3 + 2], i == LEG_RF || i == LEG_RB || i == LEG_RM);
		}
		lastStep = TRIPOD2;
		lastDir = NEUTRAL;
	}

	~Spider() { for (int i = 0; i < LEG_NUM; i++)  delete m_szLeg[i]; }

	void Init()
	{
		//// Init -- The servo angle needs to be explicitly set to 0.0 to enable.
		for (int i = 0; i < LEG_NUM; i++){
			m_szLeg[i]->MoveJoint(SpiderLeg::Hip, 0.0);
			WaitReady();
			m_szLeg[i]->MoveJoint(SpiderLeg::Knee, 0.0);
			WaitReady();
			m_szLeg[i]->MoveJoint(SpiderLeg::Ankle, 0.0);
			WaitReady();
		}
		WaitReady();
	}

	bool WaitReady()
	{
		bool bReady = false;
		while (!bReady) bReady = IsReady();
		return bReady;
	}

	bool IsReady()
	{
		bool bReady = true;
		for (int i = 0; i < LEG_NUM && bReady; i++)
			if (!m_szLeg[i]->IsReady()) bReady = false;
		return bReady;
	}

	/*
	 * Walk one step forward (tripod gait).
	 * The tripod in the air swings to (Base + Hip_Step) while the tripod on the
	 * ground pushes to (Base - Hip_Step), which moves the body forward.
	 */
	void MoveForward()
	{
		// After turning, the legs are in a turning stance: center them first
		if (lastDir == LEFT || lastDir == RIGHT) Recenter();

		// Lift whichever tripod is currently at the back (Base - Hip_Step)
		if ((lastStep == TRIPOD2 && lastDir == FWD) || (lastStep == TRIPOD1 && lastDir == BACK)){
			MoveTripod(TRIPOD1, SpiderLeg::Knee, Knee_Up_Base, Knee_Up_Base, Knee_Up_Base);
			WaitReady();
			MoveTripod(TRIPOD1, SpiderLeg::Hip, HipF_Base + Hip_Step, HipM_Base + Hip_Step, HipB_Base + Hip_Step);
			MoveTripod(TRIPOD2, SpiderLeg::Hip, HipF_Base - Hip_Step, HipM_Base - Hip_Step, HipB_Base - Hip_Step);
			WaitReady();
			MoveTripod(TRIPOD1, SpiderLeg::Knee, Knee_Down_Base, Knee_Down_Base, Knee_Down_Base);
			WaitReady();
			lastStep = TRIPOD1;
		}else{
			MoveTripod(TRIPOD2, SpiderLeg::Knee, Knee_Up_Base, Knee_Up_Base, Knee_Up_Base);
			WaitReady();
			MoveTripod(TRIPOD1, SpiderLeg::Hip, HipF_Base - Hip_Step, HipM_Base - Hip_Step, HipB_Base - Hip_Step);
			MoveTripod(TRIPOD2, SpiderLeg::Hip, HipF_Base + Hip_Step, HipM_Base + Hip_Step, HipB_Base + Hip_Step);
			WaitReady();
			MoveTripod(TRIPOD2, SpiderLeg::Knee, Knee_Down_Base, Knee_Down_Base, Knee_Down_Base);
			WaitReady();
			lastStep = TRIPOD2;
		}
		lastDir = FWD;
	}

	/*
	 * Walk one step backward. Mirror image of MoveForward:
	 * the tripod in the air swings to (Base - Hip_Step) while the tripod on the
	 * ground pushes to (Base + Hip_Step), which moves the body backward.
	 */
	void MoveBackward()
	{
		// After turning, the legs are in a turning stance: center them first
		if (lastDir == LEFT || lastDir == RIGHT) Recenter();

		// Lift whichever tripod is currently at the front (Base + Hip_Step)
		if ((lastStep == TRIPOD1 && lastDir == FWD) || (lastStep == TRIPOD2 && lastDir == BACK)){
			MoveTripod(TRIPOD1, SpiderLeg::Knee, Knee_Up_Base, Knee_Up_Base, Knee_Up_Base);
			WaitReady();
			MoveTripod(TRIPOD1, SpiderLeg::Hip, HipF_Base - Hip_Step, HipM_Base - Hip_Step, HipB_Base - Hip_Step);
			MoveTripod(TRIPOD2, SpiderLeg::Hip, HipF_Base + Hip_Step, HipM_Base + Hip_Step, HipB_Base + Hip_Step);
			WaitReady();
			MoveTripod(TRIPOD1, SpiderLeg::Knee, Knee_Down_Base, Knee_Down_Base, Knee_Down_Base);
			WaitReady();
			lastStep = TRIPOD1;
		}else{
			MoveTripod(TRIPOD2, SpiderLeg::Knee, Knee_Up_Base, Knee_Up_Base, Knee_Up_Base);
			WaitReady();
			MoveTripod(TRIPOD1, SpiderLeg::Hip, HipF_Base + Hip_Step, HipM_Base + Hip_Step, HipB_Base + Hip_Step);
			MoveTripod(TRIPOD2, SpiderLeg::Hip, HipF_Base - Hip_Step, HipM_Base - Hip_Step, HipB_Base - Hip_Step);
			WaitReady();
			MoveTripod(TRIPOD2, SpiderLeg::Knee, Knee_Down_Base, Knee_Down_Base, Knee_Down_Base);
			WaitReady();
			lastStep = TRIPOD2;
		}
		lastDir = BACK;
	}

	/*
	 * Turning in place
	 * ----------------
	 * To turn LEFT, the right legs take a forward step while the left legs take a
	 * backward step (like a tank). To turn RIGHT it is the other way around.
	 *
	 * Each tripod has legs from both sides (TRIPOD1 = RF, LM, RB and
	 * TRIPOD2 = LF, RM, LB). Working out every leg gives the same
	 * Front/Middle/Back hip offsets for both tripods, so there are only two
	 * turning stances:
	 *   Stance A: front Base+Turn_Step, middle Base-Turn_Step, back Base+Turn_Step
	 *   Stance B: front Base-Turn_Step, middle Base+Turn_Step, back Base-Turn_Step
	 * Every turn step lifts one tripod and switches A <-> B. The tripod in the
	 * air swings one way, the tripod on the ground pushes the other way, and the
	 * body rotates:
	 *   LeftTurn:  lift TRIPOD1 to get to A, lift TRIPOD2 to get to B
	 *   RightTurn: lift TRIPOD1 to get to B, lift TRIPOD2 to get to A
	 * One call = one step = a partial rotation.
	 */
	void LeftTurn()
	{
		// After walking, the legs are in a walking stance: center them first
		if (lastDir == FWD || lastDir == BACK) Recenter();

		if (!InTurnStanceA())
			TurnStep(TRIPOD1, HipF_Base + Turn_Step, HipM_Base - Turn_Step, HipB_Base + Turn_Step);	// -> stance A
		else
			TurnStep(TRIPOD2, HipF_Base - Turn_Step, HipM_Base + Turn_Step, HipB_Base - Turn_Step);	// -> stance B
		lastDir = LEFT;
	}

	void RightTurn()
	{
		// After walking, the legs are in a walking stance: center them first
		if (lastDir == FWD || lastDir == BACK) Recenter();

		if (!InTurnStanceB())
			TurnStep(TRIPOD1, HipF_Base - Turn_Step, HipM_Base + Turn_Step, HipB_Base - Turn_Step);	// -> stance B
		else
			TurnStep(TRIPOD2, HipF_Base + Turn_Step, HipM_Base - Turn_Step, HipB_Base + Turn_Step);	// -> stance A
		lastDir = RIGHT;
	}

	void MoveTripod(TRIPOD_ID Tripod, SpiderLeg::JOINT_ID Joint, float AngleF, float AngleM, float AngleB)
	{
		if (Tripod == 0){
			m_szLeg[LEG_RF]->MoveJoint(Joint, AngleF);
			m_szLeg[LEG_LM]->MoveJoint(Joint, AngleM);
			m_szLeg[LEG_RB]->MoveJoint(Joint, AngleB);
		}
		else{
			m_szLeg[LEG_LF]->MoveJoint(Joint, AngleF);
			m_szLeg[LEG_RM]->MoveJoint(Joint, AngleM);
			m_szLeg[LEG_LB]->MoveJoint(Joint, AngleB);
		}
	}

	void Standup()
	{
		bool bSuccess;

		//// Stand up  -- Adjust Hip

		float fszJoin0Angle[] = {HipF_Base, 0, HipB_Base,
								HipF_Base, 0, HipB_Base};
		for (int i = 0; i < LEG_NUM; i++)
			m_szLeg[i]->MoveJoint(SpiderLeg::Hip, fszJoin0Angle[i]);

		bSuccess = WaitReady();

		//// Stand up  -- Adjust Knee ankle
		float KneeAngle = 90;
		const float AnkleAngle = 45.0;
		while (bSuccess && KneeAngle >= 45.0)
		{
			for (int i = 0; i < LEG_NUM; i++)
			{
				m_szLeg[i]->MoveJoint(SpiderLeg::Knee, KneeAngle);
				m_szLeg[i]->MoveJoint(SpiderLeg::Ankle, AnkleAngle);
			}
			bSuccess = WaitReady();
			KneeAngle -= 5.0;
		}

		if (bSuccess) Reset();
	}

	void Reset()
	{
		float fszJoin0Angle[] = {HipF_Base, 0, HipB_Base,
								 HipF_Base, 0, HipB_Base};

		////////////////////////
		////Reset Hip Knee ankle
		for (int i = 0; i < LEG_NUM - 3; i++)
		{
			m_szLeg[i]->MoveJoint(SpiderLeg::Knee, Knee_Up_Base);
			m_szLeg[LEG_NUM - i - 1]->MoveJoint(SpiderLeg::Knee, Knee_Up_Base);
			m_szLeg[i]->MoveJoint(SpiderLeg::Hip, fszJoin0Angle[i]);
			m_szLeg[LEG_NUM - i - 1]->MoveJoint(SpiderLeg::Hip, fszJoin0Angle[LEG_NUM - i - 1]);
			m_szLeg[i]->MoveJoint(SpiderLeg::Ankle, Ankle_Base);
			m_szLeg[LEG_NUM - i - 1]->MoveJoint(SpiderLeg::Ankle, Ankle_Base);
			WaitReady();
			m_szLeg[i]->MoveJoint(SpiderLeg::Knee, Knee_Down_Base);
			m_szLeg[LEG_NUM - i - 1]->MoveJoint(SpiderLeg::Knee, Knee_Down_Base);
			WaitReady();
		}
		lastDir = NEUTRAL;	// every hip is now at its base angle
	}

private:

	// Lift one tripod, move all six hips to the given Front/Middle/Back angles,
	// then put the tripod back down. Used by LeftTurn() and RightTurn().
	void TurnStep(TRIPOD_ID lifted, float AngleF, float AngleM, float AngleB)
	{
		TRIPOD_ID grounded = (lifted == TRIPOD1) ? TRIPOD2 : TRIPOD1;

		MoveTripod(lifted, SpiderLeg::Knee, Knee_Up_Base, Knee_Up_Base, Knee_Up_Base);
		WaitReady();
		MoveTripod(lifted,   SpiderLeg::Hip, AngleF, AngleM, AngleB);	// swings through the air
		MoveTripod(grounded, SpiderLeg::Hip, AngleF, AngleM, AngleB);	// pushes on the ground -> body rotates
		WaitReady();
		MoveTripod(lifted, SpiderLeg::Knee, Knee_Down_Base, Knee_Down_Base, Knee_Down_Base);
		WaitReady();
		lastStep = lifted;
	}

	bool InTurnStanceA()
	{
		return (lastStep == TRIPOD1 && lastDir == LEFT) || (lastStep == TRIPOD2 && lastDir == RIGHT);
	}

	bool InTurnStanceB()
	{
		return (lastStep == TRIPOD2 && lastDir == LEFT) || (lastStep == TRIPOD1 && lastDir == RIGHT);
	}

	// Put every hip back to its base angle without moving the body: lift one
	// tripod, center its hips, put it down, then do the same for the other one.
	// Walking and turning use different leg stances, so this runs whenever the
	// spider switches between them.
	void Recenter()
	{
		TRIPOD_ID order[TRIPOD_NUM] = {TRIPOD1, TRIPOD2};
		for (int t = 0; t < TRIPOD_NUM; t++)
		{
			MoveTripod(order[t], SpiderLeg::Knee, Knee_Up_Base, Knee_Up_Base, Knee_Up_Base);
			WaitReady();
			MoveTripod(order[t], SpiderLeg::Hip, HipF_Base, HipM_Base, HipB_Base);
			WaitReady();
			MoveTripod(order[t], SpiderLeg::Knee, Knee_Down_Base, Knee_Down_Base, Knee_Down_Base);
			WaitReady();
		}
		lastDir = NEUTRAL;
	}

};
