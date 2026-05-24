#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
using namespace std;
struct player
{
	bool pro;
	string nickname;
	string character;
	unsigned int mmr;
};
void queue_tour(player info, vector <player>& infos)
{
	if (info.pro)
	{
		infos.insert(infos.begin(), info);
	}
	else
	{
		infos.push_back(info);
	}
}
void queue_tour_delete(player info, vector <player>& infos)
{
	for (int i = 0; i < infos.size(); i++)
	{
		if (infos[i].nickname == info.nickname) infos.erase(infos.begin() + i, infos.begin() + i + 1);
	}
}
void pause()
{
	cout << "Нажмите Enter для продолжения..." << endl;
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	cin.get();
}
void paus()
{
	cout << "Нажмите Enter для продолжения..." << endl;
	cin.get();
}
void clear()
{
	cout << "\033[2J\033[1;1H";
}
void separation(string in, vector <string>& in_sep)
{
	string str;
	int i = 0;
	while (true)
	{
		if (i == in.length())
		{
			in_sep.push_back(str);
			break;
		}
		if (in[i] == ' ')
		{
			in_sep.push_back(str);
			str.clear();
			i++;
			continue;
		}
		str += in[i];
		i++;
	}
}
int priority(char c)
{
	switch (c)
	{
		case '+': return 1;
		case '-': return 1;
		case '*': return 2;
		case '/': return 2;
	}
}
void show_out(vector <string> out)
{
	cout << "Нынешнее выражение: ";
	for (int i = 0; i < out.size(); i++) cout << out[i] << ' ';
	cout << endl;
}
void show_stack(vector <char> stack)
{
	cout << "Нынешний стак: ";
	for (int i = 0; i < stack.size(); i++) cout << stack[i] << ' ';
	cout << endl;
}
bool check_if_oper(string c)
{
	for (int i = 0; i < c.length(); i++)
	{
		if (c[i] == '+' or c[i] == '-' or c[i] == '*' or c[i] == '/' or c[i] == '(' or c[i] == ')') return 1;
	}
	return 0;
}
bool check_if_act(string c)
{
	if (c[0] == '+' or c[0] == '-' or c[0] == '*' or c[0] == '/') return 1;
	return 0;
}
void OPN(vector <string> in_sep, vector <string>& out, vector <char>& stack)
{
	out.clear();
	for (int i = 0; i < in_sep.size(); i++)
	{
		if (!check_if_oper(in_sep[i]))
		{
			out.push_back(in_sep[i]);
			show_out(out);
			show_stack(stack);
			continue;
		}
		if (check_if_oper(in_sep[i]))
		{
			if (!stack.empty() and stack[stack.size() - 1] == '(')
			{
				stack.push_back(in_sep[i][0]);
				show_out(out);
				show_stack(stack);
				continue;
			}
			if (in_sep[i][0] == ')')
			{
				string str;
				str = "";
				str += stack[stack.size() - 1];
				out.push_back(str);
				stack.pop_back();
				stack.pop_back();
				show_out(out);
				show_stack(stack);
				continue;
			}
			if (in_sep[i][0] == '(')
			{
				stack.push_back(in_sep[i][0]);
				show_out(out);
				show_stack(stack);
				continue;
			}
			while (true)
			{
				if (!stack.empty() and priority(in_sep[i][0]) <= priority(stack[stack.size() - 1]))
				{
					string str;
					str = "";
					str += stack[stack.size() - 1];
					out.push_back(str);
					stack.pop_back();
					show_out(out);
					show_stack(stack);
					continue;
				}
				stack.push_back(in_sep[i][0]);
				show_out(out);
				show_stack(stack);
				break;
			}

		}
	}
	while (!stack.empty())
	{
		string str;
		str = "";
		str += stack[stack.size() - 1];
		out.push_back(str);
		stack.pop_back();
		show_out(out);
		show_stack(stack);
	}
}
void PPN(vector <string> in_sep, vector <string>& out, vector <char>& stack)
{
	out.clear();
	vector <string> in_sep_reverse;
	for (int i = in_sep.size() - 1; i >= 0; i--)
	{
		in_sep_reverse.push_back(in_sep[i]);
	}
	show_out(in_sep_reverse);
	for (int i = 0; i < in_sep_reverse.size(); i++)
	{
		if (in_sep_reverse[i][0] == '(')
		{
			in_sep_reverse[i][0] = ')';
			continue;
		}
		if (in_sep_reverse[i][0] == ')')
		{
			in_sep_reverse[i][0] = '(';
			continue;
		}
	}
	show_out(in_sep_reverse);
	OPN(in_sep_reverse, out, stack);
	vector <string> out_reverse;
	out_reverse = out;
	out.clear();
	for (int i = out_reverse.size() - 1; i >= 0; i--)
	{
		out.push_back(out_reverse[i]);
	}
	show_out(out);
}
void OPN_0(vector <string> in_sep, vector <string>& out, vector <char>& stack)
{
	out.clear();
	for (int i = 0; i < in_sep.size(); i++)
	{
		if (!check_if_oper(in_sep[i]))
		{
			out.push_back(in_sep[i]);
			continue;
		}
		if (check_if_oper(in_sep[i]))
		{
			if (!stack.empty() and stack[stack.size() - 1] == '(')
			{
				stack.push_back(in_sep[i][0]);
				continue;
			}
			if (in_sep[i][0] == ')')
			{
				string str;
				str = "";
				str += stack[stack.size() - 1];
				out.push_back(str);
				stack.pop_back();
				stack.pop_back();
				continue;
			}
			if (in_sep[i][0] == '(')
			{
				stack.push_back(in_sep[i][0]);
				continue;
			}
			while (true)
			{
				if (!stack.empty() and priority(in_sep[i][0]) <= priority(stack[stack.size() - 1]))
				{
					string str;
					str = "";
					str += stack[stack.size() - 1];
					out.push_back(str);
					stack.pop_back();
					continue;
				}
				stack.push_back(in_sep[i][0]);
				break;
			}

		}
	}
	while (!stack.empty())
	{
		string str;
		str = "";
		str += stack[stack.size() - 1];
		out.push_back(str);
		stack.pop_back();
	}
	show_out(out);
}
void OPN_calculation(vector <string> out)
{
	while (out.size() != 1)
	{
		for (int i = 0; i < out.size(); i++)
		{
			if (check_if_oper(out[i]))
			{
				if (out[i][0] == '+')
				{
					out[i] = to_string(stoi(out[i - 2]) + stoi(out[i - 1]));
				}
				if (out[i][0] == '-')
				{
					out[i] = to_string(stoi(out[i - 2]) - stoi(out[i - 1]));
				}
				if (out[i][0] == '*')
				{
					out[i] = to_string(stoi(out[i - 2]) * stoi(out[i - 1]));
				}
				if (out[i][0] == '/')
				{
					out[i] = to_string(stoi(out[i - 2]) / stoi(out[i - 1]));
				}
				out.erase(out.begin() + (i-2), out.begin() + i);
				show_out(out);
				break;
			}
		}
	}
	cout << out[0] << endl;

}
void PPN_calculation(vector <string> out)
{
	while (out.size() != 1)
	{
		for (int i = out.size() - 1; i >= 0; i--)
		{
			if (check_if_oper(out[i]))
			{
				if (out[i][0] == '+')
				{
					out[i] = to_string(stoi(out[i + 1]) + stoi(out[i + 2]));
				}
				if (out[i][0] == '-')
				{
					out[i] = to_string(stoi(out[i + 1]) - stoi(out[i + 2]));
				}
				if (out[i][0] == '*')
				{
					out[i] = to_string(stoi(out[i + 1]) * stoi(out[i + 2]));
				}
				if (out[i][0] == '/')
				{
					out[i] = to_string(stoi(out[i + 1]) / stoi(out[i + 2]));
				}
				out.erase(out.begin() + (i + 1), out.begin() + (i + 3));
				show_out(out);
				break;
			}
		}
	}
	cout << out[0] << endl;
}
void simple_calculation(vector <string> in_sep, vector <string> out, vector <char> stack)
{
	OPN_0(in_sep, out, stack);
	OPN_calculation(out);
}
void print(vector <string> out)
{
	for (int i = 0; i < out.size(); i++)
	{
		cout << out[i] << ' ';
	}
	cout << endl;
}
bool simple_check(vector <string> out)
{
	for (int i = 0; i < out.size() - 1; i++)
	{
		if (check_if_act(out[i]) and check_if_act(out[i + 1]))
		{
			cout << "Нарушен порядок операндов и операторов" << endl;
			return 1;
		}
		if (!check_if_oper(out[i]) and !check_if_oper(out[i + 1]))
		{
			cout << "Нарушен порядок операндов и операторов" << endl;
			return 1;
		}
		if (check_if_act(out[0]) or check_if_act(out[out.size() - 1]))
		{
			cout << "Неверная позиция для оператора" << endl;
			return 1;
		}
	}
	cout << "Ошибок в записи выражения не найдено" << endl;
	return 0;
}
bool simple_check_0(vector <string> out)
{
	for (int i = 0; i < out.size() - 1; i++)
	{
		if (check_if_act(out[i]) and check_if_act(out[i + 1]))
		{
			return 1;
		}
		if (!check_if_oper(out[i]) and !check_if_oper(out[i + 1]))
		{
			return 1;
		}
		if (check_if_act(out[0]) or check_if_act(out[out.size() - 1]))
		{
			return 1;
		}
	}
	return 0;
}
bool OPN_check(vector <string> out)
{
	if (check_if_oper(out[0]) or check_if_oper(out[1]))
	{
		cout << "Неверная постановка операторов" << endl;
		return 1;
	}
	if (!check_if_oper(out[out.size() - 1]))
	{
		cout << "Неверная постановка операндов" << endl;
		return 1;
	}
	for (int i = 0; i < out.size(); i++)
	{
		if (out[i][0] == '(' or out[i][0] == ')')
		{
			cout << "Наличие скобок в записи" << endl;
			return 1;
		}
	}

	cout << "Ошибок в записи выражения не найдено" << endl;
	return 0;
}
bool OPN_check_0(vector <string> out)
{
	if (check_if_oper(out[0]) or check_if_oper(out[1]))
	{
		return 1;
	}
	if (!check_if_oper(out[out.size() - 1]))
	{
		return 1;
	}
	for (int i = 0; i < out.size(); i++)
	{
		if (out[i][0] == '(' or out[i][0] == ')')
		{
			return 1;
		}
	}

	return 0;
}
bool PPN_check(vector <string> out)
{
	if (check_if_oper(out[out.size() - 1]) or check_if_oper(out[out.size() - 2]))
	{
		cout << "Неверная постановка операторов" << endl;
		return 1;
	}
	if (!check_if_oper(out[0]))
	{
		cout << "Неверная постановка операндов" << endl;
		return 1;
	}
	for (int i = 0; i < out.size(); i++)
	{
		if (out[i][0] == '(' or out[i][0] == ')')
		{
			cout << "Наличие скобок в записи" << endl;
			return 1;
		}
	}

	cout << "Ошибок в записи выражения не найдено" << endl;
	return 0;
}
bool PPN_check_0(vector <string> out)
{
	if (check_if_oper(out[out.size() - 1]) or check_if_oper(out[out.size() - 2]))
	{
		return 1;
	}
	if (!check_if_oper(out[0]))
	{
		return 1;
	}
	for (int i = 0; i < out.size(); i++)
	{
		if (out[i][0] == '(' or out[i][0] == ')')
		{
			return 1;
		}
	}

	return 0;
}
int main()
{
	setlocale(LC_ALL, "Russian");
	vector <string> out;
	vector <char> stack;
	string in;
	vector <string> in_sep;
	short choice;
	do
	{
		in.clear();
		in_sep.clear();
		out.clear();
		stack.clear();
		cout << "Это программа для работы с ПН (польская нотация) и ОПН (обратная польская нотация)\nПрограмма не поддерживает возведение в степень, а также нахождение остатка от деления (при введении выражений нужно отделять каждый элемент пробелом от предыдущего)\n1 - преобразовать введенное выражение в ПН и ОПН\n2 - проверить введенное выражение на корректность в одной из форм записи\n3 - посчитать значение введенного выражения" << endl;
		cin >> choice;
		switch (choice)
		{
			case 1:
				clear();
				cout << "Введите выражение в обычной форме" << endl;
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				getline(cin, in);
				separation(in, in_sep);
				if (simple_check_0(in_sep))
				{
					cout << "Неправильно записано выражение" << endl;
					pause();
					clear();
					break;
				}
				cout << "Укажите, в какую форму записи хотели бы перевести выражение:\n1 - ОПН\n2 - ПН" << endl;
				cin >> choice;
				if (choice == 1) OPN(in_sep, out, stack);
				if (choice == 2) PPN(in_sep, out, stack);
				pause();
				clear();
				break;
			case 2:
				clear();
				cout << "Введите тип выражения, которое хотели бы проверить на корректность\n1 - обычное выражение\n2 - ОПН\n3 - ПН" << endl;
				cin >> choice;
				cout << "Введите выражение" << endl;
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				getline(cin, in);
				separation(in, in_sep);
				if (choice == 1) simple_check(in_sep);
				if (choice == 2) OPN_check(in_sep);
				if (choice == 3) PPN_check(in_sep);
				paus();
				clear();
				break;
			case 3:
				clear();
				cout << "Введите тип выражения, которое хотели бы посчитать\n1 - обычное выражение\n2 - ОПН\n3 - ПН" << endl;
				cin >> choice;
				cout << "Введите выражение" << endl;
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				getline(cin, in);
				separation(in, in_sep);
				if (choice == 1)
				{
					if (simple_check_0(in_sep))
					{
						cout << "Неправильно записано выражение" << endl;
						paus();
						clear();
						break;
					}
					simple_calculation(in_sep, out, stack);
				}
				if (choice == 2)
				{
					if (OPN_check_0(in_sep))
					{
						cout << "Неправильно записано выражение" << endl;
						paus();
						clear();
						break;
					}
					OPN_calculation(in_sep);
				}
				if (choice == 3)
				{
					if (PPN_check_0(in_sep))
					{
						cout << "Неправильно записано выражение" << endl;
						paus();
						clear();
						break;
					}
					PPN_calculation(in_sep);
				}
				paus();
				clear();
				break;
		}
	} while (choice);
	return 0;
}