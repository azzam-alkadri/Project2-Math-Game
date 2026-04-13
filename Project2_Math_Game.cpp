#include <iostream>  
#include <string>    
#include <cstdlib>   
#include <ctime>     

using namespace std;

enum enQuestionsLevel { EasyLevel = 1, MedLevel = 2, HardLevel = 3, Mix = 4 };

enum enOperationType { Add = 1, Sub = 2, Mult = 3, Div = 4, MixOp = 5 };

string GetOpTypeSymbol(enOperationType OpType)
{
    switch (OpType)
    {
    case enOperationType::Add:
        return "+";
    case enOperationType::Sub:
        return "-";
    case enOperationType::Mult:
        return "x";
    case enOperationType::Div:
        return "/";
    default:
        return "Mix";
    }
}

string GetQuestionLevelText(enQuestionsLevel QuestionLevel)
{
    string arrQuestionLevelText[4] = { "Easy","Medium","Hard","Mixed" };
    return arrQuestionLevelText[QuestionLevel - 1];
}

int RandomNumber(int From, int To)
{
    return rand() % (To - From + 1) + From;
}

void SetScreenColor(bool Right)
{
    if (Right)
        system("color 2F");
    else
    {
        system("color 4F");
        cout << "\a";
    }
}

short ReadHowManyOfQuestions() {

    short NumberOfQuestions;
    do {
        cout << "How Many Questions Do You Want to answer ?";
        cin >> NumberOfQuestions;
    } while (NumberOfQuestions < 1 || NumberOfQuestions>10);

    return NumberOfQuestions;
}

enQuestionsLevel ReadQuestionLevel() {

    short QuestionLevel = 0;
    do {
        cout << " Enter Questions Level  [1] Easy , [2] Med ,[3] Hard , [4] Mix ?";
        cin >> QuestionLevel;
    } while (QuestionLevel < 1 || QuestionLevel>4);

    return (enQuestionsLevel)QuestionLevel;

}

enOperationType ReadOperationType() {

    short OpType = 0;
    do {
        cout << " Enter  Operation Type [1] Add , [2] Sub ,[3] Mult , [4] Div ,  [5] Mix ?";

        cin >> OpType;
    } while (OpType < 1 || OpType > 5);

    return (enOperationType)OpType;

}

struct stQuestion
{
    int Number1 = 0;
    int Number2 = 0;
    enOperationType OperationType;
    enQuestionsLevel QuestionLevel;
    int CorrectAnswer = 0;
    int PlayerAnswer = 0;
    bool AnswerResult = false;
};

struct stQuizz
{
    stQuestion QuestionList[100];
    short NumberOfQuestions;
    enQuestionsLevel QuestionsLevel;
    enOperationType OpType;
    short NumberOfWrongAnswers = 0;
    short NumberOfRightAnswers = 0;
    bool isPass = false;
};

int SimpleCalculator(int Number1, int Number2, enOperationType OpType)
{
    switch (OpType)
    {
    case enOperationType::Add:
        return Number1 + Number2;
    case enOperationType::Sub:
        return Number1 - Number2;
    case enOperationType::Mult:
        return Number1 * Number2;
    case enOperationType::Div:
        return (Number2 != 0) ? (Number1 / Number2) : 0;  // Avoid division by zero.
    default:
        return Number1 + Number2;
    }
}

enOperationType GetRandomOperationType()
{
    return (enOperationType)RandomNumber(1, 4);
}

stQuestion GenerateQuestion(enQuestionsLevel QuestionLevel, enOperationType OpType)
{
    stQuestion Question;

    if (QuestionLevel == enQuestionsLevel::Mix)
        QuestionLevel = (enQuestionsLevel)RandomNumber(1, 3);

    if (OpType == enOperationType::MixOp)
        OpType = GetRandomOperationType();

    Question.OperationType = OpType;

    switch (QuestionLevel)
    {
    case enQuestionsLevel::EasyLevel:
        Question.Number1 = RandomNumber(1, 10);
        Question.Number2 = RandomNumber(1, 10);

        Question.CorrectAnswer = SimpleCalculator(Question.Number1, Question.Number2, Question.OperationType);
        Question.QuestionLevel = QuestionLevel;
        return Question;

    case enQuestionsLevel::MedLevel:
        Question.Number1 = RandomNumber(10, 50);
        Question.Number2 = RandomNumber(10, 50);

        Question.CorrectAnswer = SimpleCalculator(Question.Number1, Question.Number2, Question.OperationType);
        Question.QuestionLevel = QuestionLevel;
        return Question;

    case enQuestionsLevel::HardLevel:
        Question.Number1 = RandomNumber(50, 100);
        Question.Number2 = RandomNumber(50, 100);

        Question.CorrectAnswer = SimpleCalculator(Question.Number1, Question.Number2, Question.OperationType);
        Question.QuestionLevel = QuestionLevel;
        return Question;
    }




}

void GenerateQuizzQuestions(stQuizz& Quizz)
{

    for (short Question = 0; Question < Quizz.NumberOfQuestions; Question++)
    {
        Quizz.QuestionList[Question] = GenerateQuestion(Quizz.QuestionsLevel, Quizz.OpType);
    }
}

int ReadQuestionsAnswer()
{
    int Answer;
    cin >> Answer;

    return Answer;
}

void PrintTheQuestions(stQuizz Quizz, short QuestionNumber)
{
    cout << "Question [ " << QuestionNumber + 1 << "/" << Quizz.NumberOfQuestions << "] \n \n";
    cout << Quizz.QuestionList[QuestionNumber].Number1 << endl;
    cout << Quizz.QuestionList[QuestionNumber].Number2 << " ";
    cout << GetOpTypeSymbol(Quizz.QuestionList[QuestionNumber].OperationType);
    cout << "\n---------------" << endl;
}

void CorrectTheQuestionAnswer(stQuizz& Quizz, short QuestionNumber)
{
    if (Quizz.QuestionList[QuestionNumber].PlayerAnswer != Quizz.QuestionList[QuestionNumber].CorrectAnswer)
    {
        Quizz.QuestionList[QuestionNumber].AnswerResult = false;
        Quizz.NumberOfWrongAnswers++;
        cout << "Wrong Answer :-( \n";
        cout << "The Right Answer is: ";
        cout << Quizz.QuestionList[QuestionNumber].CorrectAnswer << endl;
        cout << "=================" << endl;
    }
    else
    {
        Quizz.QuestionList[QuestionNumber].AnswerResult = true;
        Quizz.NumberOfRightAnswers++;

        cout << "Right Answer :-)\n \n";
        cout << "=================" << endl;

    }

    SetScreenColor(Quizz.QuestionList[QuestionNumber].AnswerResult);
}

void AskAndCorrectQuestionListAnswers(stQuizz& Quizz)
{
    for (short QuestionNumber = 0; QuestionNumber < Quizz.NumberOfQuestions; QuestionNumber++)
    {
        PrintTheQuestions(Quizz, QuestionNumber);
        Quizz.QuestionList[QuestionNumber].PlayerAnswer = ReadQuestionsAnswer();
        CorrectTheQuestionAnswer(Quizz, QuestionNumber);

    }
    Quizz.isPass = (Quizz.NumberOfRightAnswers > Quizz.NumberOfWrongAnswers);

}

string GetFinalResultsText(bool True)
{
    if (True)
        return "Pass :-)";
    else
        return "Fail :-( ";
}

void PrintQuizzResult(stQuizz& Quizz)
{
    cout << "\n______________________________\n" << endl;;
    cout << " Final Results is " << GetFinalResultsText(Quizz.isPass) << endl;
    cout << "\n______________________________\n";
    cout << endl;
    cout << "Number OF Questions    : " << Quizz.NumberOfQuestions << endl;
    cout << "Question Level         : " << GetQuestionLevelText(Quizz.QuestionsLevel) << endl;
    cout << "Operatin Type          : " << GetOpTypeSymbol(Quizz.OpType) << endl;
    cout << "Number Of Right Answers: " << Quizz.NumberOfRightAnswers << endl;
    cout << "Number Of Wrong Answers: " << Quizz.NumberOfWrongAnswers;
    cout << "\n______________________________\n";
}

void PlayMathGame()
{
    stQuizz Quizz;

    Quizz.NumberOfQuestions = ReadHowManyOfQuestions();
    Quizz.QuestionsLevel = ReadQuestionLevel();
    Quizz.OpType = ReadOperationType();

    GenerateQuizzQuestions(Quizz);

    AskAndCorrectQuestionListAnswers(Quizz);

    PrintQuizzResult(Quizz);

}

void ResetScreen() {

    system("cls");
    system("Color 0F");
}

void StartGame()
{
    char PlayAgain = 'Y';
    do
    {
        ResetScreen();

        PlayMathGame();

        cout << "\nDo you want to play again? (Y/N): ";
        cin >> PlayAgain;

    } while (PlayAgain == 'Y' || PlayAgain == 'y');
}

int main() {

    srand((unsigned)time(NULL));

    StartGame();

    return 0;

}