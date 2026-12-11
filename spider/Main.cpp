#include <iostream>
#include "Spider.cpp"

using namespace std;

int main(int argc, char *argv[])
{
    Spider Spider;

	cout << "Spider Init" << endl;
	Spider.Init();
	
	cout << "Spider Standup" << endl;	
	Spider.Standup();

	MMap adc; // obj for photo
	adc.Reg32_Write(ADC_0_BASE + 4, 1);	// ADC keeps converting on its own

	cout << "Waiting for Command..." << endl;
	bool done = false;
	while (!done)
	{
		char cmd_chr;
		cout << "Light: " << (adc.Reg32_Read(ADC_0_BASE) & 0xFFF) << endl;	// A0, 0-4095, brighter = bigger
		cout << "Enter Next Command: ";
		// cin >> cmd_chr;
		
		// switch (cmd_chr)
		// {
		// 	case 'w':
		// 		cout << "CMD_FORDWARD" << endl;
		// 		Spider.MoveForward();
		// 		break;
		// 	case 'd':
		// 		cout << "CMD_RIGHT" << endl;
		// 		Spider.TurnRight();
		// 		break;
		// 	case 'a':
		// 		cout << "CMD_LEFT" << endl;
		// 		Spider.TurnLeft();
		// 		break;
		// 	case 's':
		// 		cout << "CMD_BACKWARD" << endl;
		// 		Spider.MoveBackward();
		// 		break;
		// 	case 'q':
		// 		cout << "CMD_STOP" << endl;
		// 		done = true;
		// 		break;
		// 	default:
		// 		cout << "IDLE or UNKNOWN COMMAND" << endl;
		// 		break;
		// }



			if ((adc.Reg32_Read(ADC_0_BASE) & 0xFFF) > 2550){
				Spider.MoveForward();
			}
			else if ((adc.Reg32_Read(ADC_0_BASE) & 0xFFF) < 1600){
				Spider.MoveBackward(); 
			}







	}

	return 0;
}
