#pragma once
#include "clsMainScreen.h"

class clsLoginScreen :
	protected clsScreen
{
private:

	static bool _Login()
	{
		bool LoginFaild = false;
		string Username, Password;
		short FailedLoginCounter = 3;

		do
		{
			if (LoginFaild)
			{
				FailedLoginCounter--;

				cout << "\nInvlaid Username/Password!\n\n";
				cout << "You have " << FailedLoginCounter << " attempts left.\n";
			}
			if (FailedLoginCounter == 0)
			{
				cout << "You have exceeded the maximum number of attempts. Exiting...\n";
				return false;
			}
			cout << "Enter Username? ";
			cin >> Username;
			cout << "Enter Password? ";
			cin >> Password;

			CurrentUser = clsUser::Find(Username, Password);

			LoginFaild = CurrentUser.IsEmpty();
		} while (LoginFaild);

		CurrentUser.RegisterLogin();
		clsMainScreen::ShowMainMenue();

		return true;
	}

public:

	static bool ShowLoginScreen()
	{
		system("cls");
		_DrawScreenHeader("\t  Login Screen");
		return _Login();
	}
};