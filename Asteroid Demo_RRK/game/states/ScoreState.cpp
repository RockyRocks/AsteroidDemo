#include "ScoreState.h"

ScoreState::ScoreState(void)
: BaseState(ID_SCORE_STATE.getStr().c_str())
{
	m_pController = NULL;
	m_pSoundsystem = NULL;
	if(!LoadScoreInfo())
	{
		// If file not found load default values
		LoadDefaultScores();
	}
}

ScoreState::~ScoreState(void)
{
}

void ScoreState::start()
{
	m_pController = Engine::GetInstance()->getControllerInput();
	// show the exit title ui page
	Engine::GetInstance()->getGuiSystem()->SelectPage(ID_SCORE_PAGE.getStr());
	
	LoadCurrentScores();
	if(m_nGameMode == 0)
	{
		CheckforHighScore(m_Player1, m_EasyModeScoreP1);
		CheckforHighScore(m_Player2, m_EasyModeScoreP2);
	}
	else
	{
		CheckforHighScore(m_Player1, m_NormalModeScoreP1);
		CheckforHighScore(m_Player2, m_NormalModeScoreP2);
	}
}

void ScoreState::stop()
{
	m_pController = NULL;
}

void ScoreState::update()
{
	UpdateScores();
	processInput();
}

void ScoreState::processInput()
{
	if(m_pController != NULL)
	{
		if(m_pController->ActionKeysActive(ACTIONS_QUIT, false) ||
		   m_pController->ActionKeysActive(ACTIONS_SPACE, false))
		{
			// go back to title screen
			StateManager::GetInstance()->makeCurrentState(ID_TITLE_STATE.getHashValue());
			Engine::GetInstance()->loadState();
		}
	}
}

void ScoreState::LoadCurrentScores()
{
	m_CurrentScoreP1.SetScore(m_Player1.GetScore());
	m_CurrentScoreP1.SetScoreString(NumtoString(m_Player1.GetScore(), false));

	m_CurrentScoreP1.SetRound(m_Player1.GetRound());
	m_CurrentScoreP1.SetRoundString(NumtoString(m_Player1.GetRound(), true));

	m_CurrentScoreP2.SetScore(m_Player2.GetScore());
	m_CurrentScoreP2.SetScoreString(NumtoString(m_Player2.GetScore(), false));

	m_CurrentScoreP2.SetRound(m_Player2.GetRound());
	m_CurrentScoreP2.SetRoundString(NumtoString(m_Player2.GetRound(), true));
}

void ScoreState::LoadDefaultScores()
{
	m_NormalModeScoreP1.SetScore(11999);
	m_NormalModeScoreP1.SetScoreString(NumtoString(11999, false));

	m_NormalModeScoreP1.SetRound(6);
	m_NormalModeScoreP1.SetRoundString(NumtoString(6, true));

	m_NormalModeScoreP2.SetScore(8967);
	m_NormalModeScoreP2.SetScoreString(NumtoString(8967, false));

	m_NormalModeScoreP2.SetRound(4);
	m_NormalModeScoreP2.SetRoundString(NumtoString(4, true));


	m_EasyModeScoreP1.SetScore(45678);
	m_EasyModeScoreP1.SetScoreString(NumtoString(45678, false));

	m_EasyModeScoreP1.SetRound(8);
	m_EasyModeScoreP1.SetRoundString(NumtoString(8, true));

	m_EasyModeScoreP2.SetScore(23567);
	m_EasyModeScoreP2.SetScoreString(NumtoString(23567, false));

	m_EasyModeScoreP2.SetRound(5);
	m_EasyModeScoreP2.SetRoundString(NumtoString(5, true));
}

void ScoreState::UpdateScores()
{
	ostringstream opStr;
	opStr<<"PLAYER 1 > "<<m_CurrentScoreP1.GetScoreString();
	GUI::GUISystem::GetInstance()->GetPage(ID_SCORE_PAGE.getStr())->GetComponent("score2")->SetLabel(opStr.str());

	opStr.str("");
	opStr<<"PLAYER 2 > "<<m_CurrentScoreP2.GetScoreString();
	GUI::GUISystem::GetInstance()->GetPage(ID_SCORE_PAGE.getStr())->GetComponent("score3")->SetLabel(opStr.str());
	opStr.str("");
	opStr<<"ROUND REACHED > "<<m_CurrentScoreP1.GetRoundString();
	GUI::GUISystem::GetInstance()->GetPage(ID_SCORE_PAGE.getStr())->GetComponent("score4")->SetLabel(opStr.str());
	//
	//// high score in Normal mode
	opStr.str("");
	opStr<<"PLAYER 1 > " <<m_NormalModeScoreP1.GetScoreString()<< "(ROUND > "<<m_NormalModeScoreP1.GetRoundString()<< ")";
	GUI::GUISystem::GetInstance()->GetPage(ID_SCORE_PAGE.getStr())->GetComponent("score6")->SetLabel(opStr.str());
	opStr.str("");
	opStr<<"PLAYER 2 > " <<m_NormalModeScoreP2.GetScoreString()<< "(ROUND > "<<m_NormalModeScoreP2.GetRoundString()<< ")";
	GUI::GUISystem::GetInstance()->GetPage(ID_SCORE_PAGE.getStr())->GetComponent("score7")->SetLabel(opStr.str());
	//
	//// High score in Easy mode
	opStr.str("");
	opStr<<"PLAYER 1 > " <<m_EasyModeScoreP1.GetScoreString()<< "(ROUND > "<<m_EasyModeScoreP1.GetRoundString()<< ")";
	GUI::GUISystem::GetInstance()->GetPage(ID_SCORE_PAGE.getStr())->GetComponent("score9")->SetLabel(opStr.str());
	opStr.str("");
	opStr<<"PLAYER 2 > " <<m_EasyModeScoreP2.GetScoreString()<< "(ROUND > "<<m_EasyModeScoreP2.GetRoundString()<< ")";
	GUI::GUISystem::GetInstance()->GetPage(ID_SCORE_PAGE.getStr())->GetComponent("score10")->SetLabel(opStr.str());
}


void ScoreState::CheckforHighScore(PlayerScore &CurrentPlayerScore, PlayerScore &UpdatePlayerScore)
{
	if(CurrentPlayerScore.GetScore() > UpdatePlayerScore.GetScore())
	{
		UpdatePlayerScore.SetScore(CurrentPlayerScore.GetScore());
		UpdatePlayerScore.SetScoreString(NumtoString(CurrentPlayerScore.GetScore(), false));

		UpdatePlayerScore.SetRound(CurrentPlayerScore.GetRound());
		UpdatePlayerScore.SetRoundString(NumtoString(CurrentPlayerScore.GetRound(), true));
	}
}


bool ScoreState::LoadScoreInfo()
{
	ifstream	fin;
	fin.open("ScoreBoard.Rocky", ifstream::in);
	if(!fin.is_open())
	{
		return false;
	}
	while(!fin.eof())
	{
		char cReadChar[256];
		int nLengthOfLine = Readtheline(&fin,cReadChar, sizeof(cReadChar));
		if(nLengthOfLine == 0)continue;
		istrstream streamin (cReadChar, nLengthOfLine);
		string temp="";
		streamin>>temp;
		if(!_stricmp(temp.c_str(), "Scores"))
		{
			AssginCurrentScore(&fin,3, m_CurrentScoreP1, m_CurrentScoreP2, true);
		}
		if(!_stricmp(temp.c_str(), "HighScoreNormal"))
		{
			AssginCurrentScore(&fin,4, m_NormalModeScoreP1, m_NormalModeScoreP2, false);
		}
		if(!_stricmp(temp.c_str(), "HighScoreEasy"))
		{
			AssginCurrentScore(&fin,4, m_EasyModeScoreP1, m_EasyModeScoreP2, false);
		}
	}
	fin.close();
	return true;
}

/*
The function is to read the line from the script
*/
const int ScoreState::Readtheline(ifstream *fin, char *pOutputStr, const int &nStrSize)
{
	if (!fin || !pOutputStr || nStrSize <= 0)
		return 0;

	std::string line;
	if (!std::getline(*fin, line))
		return 0;

	if (!line.empty() && line[line.size() - 1] == '\r')
		line.erase(line.size() - 1);

	if (line.empty())
		return 0;

	if (line.size() >= 256)
		line.resize(255);

	if (line.size() >= 2 && line[0] == '/' && line[1] == '/') //check for comments
		return 0;

	char cLineBuffer[256], cFormattedBuff[256];
	strcpy_s(cLineBuffer, sizeof(cLineBuffer), line.c_str());

	int nNewLength = TrimString(static_cast<int>(line.size()), cLineBuffer, cFormattedBuff);
	int nLengthOfLine = RemoveSpaces(nNewLength, cFormattedBuff, cLineBuffer);
	strcpy_s(pOutputStr, nStrSize, cLineBuffer);
	return nLengthOfLine;
}

/*
The function check for comments and eliminate from the string // and /*
*/
const int ScoreState::TrimString(const int &nStrlength, const char *pInputStr, char *pOutStr)
{
	std::string s(pInputStr, (nStrlength > 0) ? nStrlength : 0);
	size_t slashPos = s.find("//");
	if (slashPos != std::string::npos)
		s.erase(slashPos);

	size_t blockPos = s.find("/*");
	if (blockPos != std::string::npos)
		s.erase(blockPos);

	if (s.size() >= 256)
		s.resize(255);

	strcpy_s(pOutStr, 256, s.c_str());
	return static_cast<int>(s.size());
}

/*
The function removes the space from the string 
*/
const int ScoreState::RemoveSpaces(const int &nStrlength, const char *pInputStr, char *pOutStr)
{
	int j=0;
	for (int nIndex =0; nIndex< nStrlength;nIndex++)
	{
		if(pInputStr[nIndex] != ' ')
		{
			pOutStr[j] = pInputStr[nIndex];
			j++;
		}
	}
	pOutStr[j] = '\0' ;
	return j;
}
/*
The function gets the data from the string e.g a =10
*/
const int ScoreState::GetValue(const int &nStrlength, const char *pInputStr, char *pOutStr)
{
	const char *eq = strchr(pInputStr, '=');
	if (eq != NULL)
	{
		int nPos = static_cast<int>(eq - pInputStr);
		int j = 0;
		for (int nIndex = nPos + 1; nIndex < nStrlength; nIndex++)
		{
			pOutStr[j] = pInputStr[nIndex];
			j++;
		}
		pOutStr[j] = '\0';
		return j;
	}
	pOutStr[0] = '\0';
	return 0;
}

/*
This function is to convert the string to lower case
*/
void ScoreState::ToLowerCase(const char *pIpStr, char *pOpstr)
{
	if(pIpStr != NULL && pOpstr != NULL)
	{
		int i;
		for (i = 0; pIpStr[i] != '\0'; i++)
		{
			pOpstr[i] = static_cast<char>(tolower(static_cast<unsigned char>(pIpStr[i])));
		}
		pOpstr[i] = '\0';
	}
}

string ScoreState::NumtoString(const int &val, const bool bTrimStr)
{
	ostringstream opStr;
	if(bTrimStr)
	{
		opStr << val;
		return opStr.str();
	}
	int clampedVal = (val < 0) ? 0 : val;
	if(clampedVal >= 10000)
	{
		opStr << clampedVal;
	}
	else if(clampedVal >= 1000)
	{
		opStr << "0" << clampedVal;
	}
	else if(clampedVal >= 100)
	{
		opStr << "00" << clampedVal;
	}
	else if(clampedVal >= 10)
	{
		opStr << "000" << clampedVal;
	}
	else
	{
		opStr << "0000" << clampedVal;
	}
	return opStr.str();
}

const int ScoreState::AssginCurrentScore(ifstream *fin, const int &nTotalParams, PlayerScore &Player1,
										 PlayerScore &Player2, const bool bCurrentScore)
{
	int nCount = 0;
	while (fin->good())
	{
		if(nCount == nTotalParams)
		{
			return 1;
		}
		else
		{
			char cReadChar[256] = {0}, cForMattedOutput[256] = {0};
			int nLengthOfLine = Readtheline(fin, cReadChar, sizeof(cReadChar));
			if(nLengthOfLine == 0)continue;
			nLengthOfLine = GetValue(nLengthOfLine, cReadChar, cForMattedOutput);
			if(nLengthOfLine <= 0)continue;
			istrstream streamin (cForMattedOutput, nLengthOfLine );
			int temp = 0;
			if (!(streamin >> temp))
				continue;
			if(nCount ==0)
			{
				Player1.SetScore(temp);
				Player1.SetScoreString(NumtoString(temp,false));
			}
			else if(nCount ==1)
			{
				if(bCurrentScore)
				{
					Player2.SetScore(temp);
					Player2.SetScoreString(NumtoString(temp, false));
				}
				else
				{
					Player1.SetRound(temp);
					Player1.SetRoundString(NumtoString(temp, true));
				}
			}
			else if(nCount ==2)
			{
				if(bCurrentScore)
				{
					Player1.SetRound(temp);
					Player1.SetRoundString(NumtoString(temp, true));
				}
				else
				{
					Player2.SetScore(temp);
					Player2.SetScoreString(NumtoString(temp, false));
				}
			}
			else if(nCount ==3)
			{
				Player2.SetRound(temp);
				Player2.SetRoundString(NumtoString(temp, true));
			}
			nCount++;
		}
	}
	return 0;
}