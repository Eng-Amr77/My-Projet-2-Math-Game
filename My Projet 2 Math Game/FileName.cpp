#include<iostream>
#include<cstdlib>
#include<string>
using namespace std;
enum enQuestionLevel { Esay = 1, Mod = 2, Hard = 3, mix = 4 };
enum EnOprtationTipy { Add = 1, Sub = 2, Mul = 3, Div = 4, Max = 5 };
string GetQuestionLevel(enQuestionLevel Level)
{
	string ArrQuestionLevel[4] = { "Easy","Mod","Hard","Mix" };
	return ArrQuestionLevel[Level - 1];
}
string  GetOptiyp(EnOprtationTipy Op)
{
	switch (Op)
	{
	case EnOprtationTipy::Add:
		return "+";

	case EnOprtationTipy::Sub:
		return "-";

	case EnOprtationTipy::Mul:
		return "*";

	case EnOprtationTipy::Div:
		return "/";
	default:
		return "Mix";

}
}
struct Stquestion
{
	int Number1 = 0;
	int Number2 = 0;
	short QwizNumber=0;
	enQuestionLevel Level;
	EnOprtationTipy OpTiyp;
	int CorractAnswer = 0;
	int PlayerAnswer = 0;
	bool AnswerResult = false;


};
struct StQwizz
{
	Stquestion Question[100];
	short NumberOfQuestions;
	short NumberRightAnswer = 0;
	short NumberWrongAnswer = 0;
	EnOprtationTipy Oprtation;
	enQuestionLevel QusLevel;
	bool IsPass = false;
};
int ReadHowManyQuestion()
{
	int Number;
	do
	{
		cout << " Please Enter Qeusion Do you Want ?\n";
		cin >> Number;
	
	} while (Number < 1 || Number>10);
	return Number;
}
 enQuestionLevel ReadQuestionLevel()
{
	short QuestionLevel = 0;
	do
	{
		cout << " Enter Question Level [1]Eesy  [2]Mod   [3]Hard    [4]Mix   ? ";
		cin >> QuestionLevel;
	} while (QuestionLevel < 1 || QuestionLevel>4);
	return (enQuestionLevel)QuestionLevel;
}
 EnOprtationTipy ReadOp()
   {
	 short Op = 0;
	 do
	 {
		 cout << " Enter Oprtion Tiyp [1]Add   [2]Sub   [3] Mul  [4] Div   [5] Max  ";
		 cin >> Op;
	 } while (Op < 1 || Op>5);
	 return (EnOprtationTipy)Op;

   }

int RandomNumber(int From, int To)
{
	int Rand;
	Rand = rand() % (To - From + 1) + From;
	return Rand;

}
int siembalCalctor(int Number1, int Number2, EnOprtationTipy Op)
{
	switch (Op)
	{
	case EnOprtationTipy::Add:
	{
		return Number1 + Number2;
	}

	case  EnOprtationTipy::Sub:
	{
		return Number1 - Number2;
	}

	case  EnOprtationTipy::Mul:
	{
		return Number1 * Number2;
	}

	case  EnOprtationTipy::Div:
	{
		return Number1 / Number2;
	}
	default:
		Number1 + Number2;

	}
}
EnOprtationTipy GetRandomOprtiontiyp()
{
	int Op = RandomNumber(1, 4);
	return (EnOprtationTipy)Op;
}
Stquestion GenrateQuestion(enQuestionLevel QuestionLevel, EnOprtationTipy Op)
{
	Stquestion Question;
	if (QuestionLevel == enQuestionLevel::mix)
	{
		QuestionLevel = (enQuestionLevel)RandomNumber(1, 3);
	}
	if (Op == EnOprtationTipy::Max)
	{
	  Op= GetRandomOprtiontiyp();
	}
	Question.OpTiyp = Op;
	switch (QuestionLevel)
	{
	case enQuestionLevel::Esay:
		Question.Number1 = RandomNumber(1, 10);
		Question.Number2 = RandomNumber(1, 10);

		Question.CorractAnswer = siembalCalctor(Question.Number1, Question.Number2, Question.OpTiyp);
		Question.Level = QuestionLevel;
		return Question;


	case enQuestionLevel::Mod:
		Question.Number1 = RandomNumber(10, 50);
		Question.Number2 = RandomNumber(10, 50);

		Question.CorractAnswer = siembalCalctor(Question.Number1, Question.Number2, Question.OpTiyp);
		Question.Level = QuestionLevel;
		return Question;

	case enQuestionLevel::Hard:
		Question.Number1 = RandomNumber(50, 100);
		Question.Number2 = RandomNumber(50, 100);

		Question.CorractAnswer = siembalCalctor(Question.Number1, Question.Number2, Question.OpTiyp);
		Question.Level = QuestionLevel;
		return Question;


	}
	return Question;
}
void GenarateQwizzQuestion(StQwizz& Qwizz)
{
	for (short Questions = 0; Questions <= Qwizz.NumberOfQuestions;Questions++)
	{
		Qwizz.Question[Questions] = GenrateQuestion(Qwizz.QusLevel, Qwizz.Oprtation);
	}

}
int ReadQustionAnswer()
{
	int Answer = 0;
	cin >> Answer;
	return Answer;

}
void ShowEscrrenColor(bool AnswerResult)
{
	
	if (AnswerResult)
	{
		system("color 2F");
	}
	else
	{
		system("color 4F");
	}
}
void PrintTheQuestion(StQwizz& Quizz, short QuestionNumber)

{
	cout << " \n";
	
	cout << "Question [" << QuestionNumber  << "/" << Quizz.NumberOfQuestions << "]\n\n";
	cout << Quizz.Question[QuestionNumber].Number1 << endl;
	cout << GetOptiyp(Quizz.Question[QuestionNumber].OpTiyp) << endl;
	cout << Quizz.Question[QuestionNumber].Number2 << endl;
	cout << "-----------" << endl;

}
void CorrectTheQuestionAnswer(StQwizz& Quizz, short QuestionNumber)
{
	if (Quizz.Question[QuestionNumber].PlayerAnswer != Quizz.Question[QuestionNumber].CorractAnswer)
	{
		Quizz.Question[QuestionNumber].AnswerResult = false;
		Quizz.NumberWrongAnswer++;

		cout << "Wrong Answer :-( /n";
		cout << " The Right Answer :";
		cout << Quizz.Question[QuestionNumber].CorractAnswer;
		cout << "\n";

	}
	else
	{
		Quizz.Question[QuestionNumber].AnswerResult = true;
		Quizz.NumberRightAnswer++;

		cout << " Right Answer :-) \n";

	}
	cout << endl;
	ShowEscrrenColor(Quizz.Question[QuestionNumber].AnswerResult);

}
void AskAndCorrctQuestion(StQwizz& Qwizz)
{
	for (short NumberofQuestion = 0;NumberofQuestion < Qwizz.NumberOfQuestions;NumberofQuestion++)
	{
		PrintTheQuestion(Qwizz, NumberofQuestion);

		Qwizz.Question[NumberofQuestion].PlayerAnswer = ReadQustionAnswer();

		CorrectTheQuestionAnswer(Qwizz, NumberofQuestion);

	}

	Qwizz.IsPass = (Qwizz.NumberRightAnswer >= Qwizz.NumberWrongAnswer);
}
string GetFinalResultsText(bool Pass)
{
	if (Pass)
		return "PASS :-)";
	else
		return "Fail :-(";

}
void PrintQuizzResult(StQwizz quizz)
{
	cout << "\n";
	cout << "-----------------------------\n\n";
	cout << " final Result is " << GetFinalResultsText(quizz.IsPass);
	cout << "\n------------------------\n\n";

	cout << "Number of Question      :" << quizz.NumberOfQuestions << endl;
	cout << "Question Level          :" << GetQuestionLevel(quizz.QusLevel) << endl;
	cout << "Oprtion tiyp            :" << GetOptiyp(quizz.Oprtation) << endl;
	cout << " Number Of Right Answer :" << quizz.NumberRightAnswer << endl;
	cout << "Number Of Wrong Answer  :" << quizz.NumberWrongAnswer << endl;
	cout << "------------------------------\n";

}

void Playqwiz()
{
	StQwizz Qwizz;
	Qwizz.NumberOfQuestions = ReadHowManyQuestion();
	Qwizz.QusLevel = ReadQuestionLevel();
	Qwizz.Oprtation = ReadOp();

	GenarateQwizzQuestion(Qwizz);

	AskAndCorrctQuestion(Qwizz);

	PrintQuizzResult(Qwizz);

}
void RestEscreen()
{
	system("cls");
	system("color  0F");
}
void StartPlay()
{
	char PlayAgen = 'y';
	do
	{
		RestEscreen();
		Playqwiz();
		cout << "Do You Want To Play Agen y/n";
		cin >> PlayAgen;
	} while (PlayAgen == 'y' || PlayAgen == 'Y');

}



int main()
{
	srand((unsigned)time(NULL));

	StartPlay();
}



