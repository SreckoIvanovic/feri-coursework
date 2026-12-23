

#include <iostream>
#include <string>
#include <math.h>
#include <queue>
#include <stack>

using namespace std;

// prototipi
bool jeOperand(char);
bool jeOperator(char);
int prioritetaOperatorja(char);
queue<char> PretvoriNizVVrsto(string);
queue<char> PretvorbaInfiksVPostfiks(queue<char>);
double IzracunajSkladovniStroj(queue<char>);
double izracunaj_izraze(string);

bool jeOperand(char c)
{
	if (c >= '0' && c <= '9')
		return true;

	return false;
}

bool jeOperator(char c)
{
	if (c == '+' || c == '-' || c == '*' || c == '/' || c == '^' || c == '(' || c == ')')
		return true;
	
	return false;
}

int prioritetaOperatorja(char c)
{
	switch (c)
	{
	case '(':
		return 4;
	case ')':
		return 4;
	case '^':
		return 3;
	case '*':
		return 2;
	case '/':
		return 2;
	case '+':
		return 1;
	case '-':
		return 1;
	
	default:
		return -1;
	}
}

queue<char> PretvoriNizVVrsto(string izraz)
{
	queue<char> infiksni_izraz;
	for (char c : izraz)
	{
		if (c != ' ')
			infiksni_izraz.push(c);
	}
	return infiksni_izraz;
}

queue<char> PretvorbaInfiksVPostfiks(queue<char> infiksni_izraz)
{
	queue<char> postfiksni_izraz;
	stack<char> pomozni_sklad;

	while (!infiksni_izraz.empty())
	{
		char c = infiksni_izraz.front();
		infiksni_izraz.pop();

		if (jeOperand(c))
		{
			postfiksni_izraz.push(c);
		}
		else if (c == '(')
		{
			pomozni_sklad.push(c);
		}
		else if (c == ')')
		{
			while (!pomozni_sklad.empty() && pomozni_sklad.top() != '(')
			{
				postfiksni_izraz.push(pomozni_sklad.top());
				pomozni_sklad.pop();
			}
			if (!pomozni_sklad.empty())
				pomozni_sklad.pop(); // izbaci '('
		}
		else if (jeOperator(c))
		{
			while (!pomozni_sklad.empty() && pomozni_sklad.top() != '(' &&
				   ((prioritetaOperatorja(c) < prioritetaOperatorja(pomozni_sklad.top())) ||
					(prioritetaOperatorja(c) == prioritetaOperatorja(pomozni_sklad.top()) && c != '^')))
			{
				postfiksni_izraz.push(pomozni_sklad.top());
				pomozni_sklad.pop();
			}
			pomozni_sklad.push(c);
		}
	}

	while (!pomozni_sklad.empty())
	{
		postfiksni_izraz.push(pomozni_sklad.top());
		pomozni_sklad.pop();
	}

	return postfiksni_izraz;
}

double IzracunajSkladovniStroj(queue<char> postfiksni_izraz)
{
	stack<double> skladovni_stroj;

	while (!postfiksni_izraz.empty())
	{
		char c = postfiksni_izraz.front();
		postfiksni_izraz.pop();

		if (jeOperand(c))
		{
			skladovni_stroj.push(c - '0');
		}
		else if (jeOperator(c))
		{
			double b = skladovni_stroj.top(); skladovni_stroj.pop();
			double a = skladovni_stroj.top(); skladovni_stroj.pop();
			double rezultat = 0;

			switch (c)
			{
				case '+': rezultat = a + b; break;
				case '-': rezultat = a - b; break;
				case '*': rezultat = a * b; break;
				case '/': rezultat = a / b; break;
				case '^': rezultat = pow(a, b); break;
			}
			skladovni_stroj.push(rezultat);
		}
	}

	// na skladu mora ostat samo rezultat
	return (skladovni_stroj.size() != 0) ? skladovni_stroj.top() : INT32_MIN;
}

double izracunaj_izraz(string izraz)
{
	// podprogram PretvoriNizVVrsto()
	queue<char> infiksni_izraz = PretvoriNizVVrsto(izraz);

	// podprogram PretvorbaInfiksVPostfiks()
	queue<char> postfiksni_izraz = PretvorbaInfiksVPostfiks(infiksni_izraz);	

	// podprogram IzracunajSkladovniStroj()
	double rezultat = IzracunajSkladovniStroj(postfiksni_izraz);

	return rezultat;
}

int main() 
{	
	string izrazi[] = {
		"1+2+3",
		"2-2*2+2",
		"2*6/3-2+2"
	};
		
	double rezultati[] = {
		6.0,
		0.0,
		4.0
	};

	int N = sizeof(izrazi) / sizeof(string);

	for (int i = 0; i < N; i++)
	{
		double rezultat = izracunaj_izraz(izrazi[i]);

		if (rezultati[i] == rezultat)
			cout << "OK" << endl;
		else
			cout << "Napačen rezultat za izraz " << izrazi[i] << ": " << rezultat << " (pričakovan rezultat: " << rezultati[i] << ")." << endl;
	}

	return 0;
}

