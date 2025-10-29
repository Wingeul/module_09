#include "RPN.hpp"
#include <cctype>

RPN::RPN(){}
RPN::~RPN(){}
RPN& RPN::operator=(const RPN &src) {
    if (this != &src) {
        this->operand = src.operand;
        this->resault = src.resault;
        this->Stack = src.Stack; 
    }
    return *this;
}
RPN::RPN(const RPN &src) {
    this->operand = src.operand;
    this->resault = src.resault;
    this->Stack = src.Stack;
}

bool RPN::operatorIsValid(char Operator)
{
	if (Operator == '/' || Operator == '+' || Operator == '-' || Operator == '*')
		return (true);
	else
		return (false);
}

void RPN::checkRpn(std::string &rpn, int index)
{
  if (!isdigit(rpn[index]) && rpn[index] != ' ' && operatorIsValid(rpn[index]) == false && rpn[index] != ' ')
    throw ": invalid char";
	if (index == 0 && !isdigit(rpn[index]))
		throw "";
	else if (isdigit(rpn[index]) && rpn[index + 1] != ' ')
		throw "";
	else if (this->operatorIsValid(rpn[index]) && rpn[index + 1] != ' '
			&& rpn[index + 1] != 0)
		throw "";
	else if (this->operatorIsValid(rpn[index]) && Stack.size() < 2)
		throw "";
}

RPN::RPN(std::string rpn) : resault(0)
{
	for (int index = 0; rpn[index]; index++)
	{
		checkRpn(rpn, index);
		if (isdigit(rpn[index]))
			Stack.push(rpn[index] - 48);
		else if (Stack.size() >= 2 && operatorIsValid(rpn[index]) == true)
		{
			operand.second = Stack.top();
			Stack.pop();
			operand.first = Stack.top();
			Stack.pop();
			if (rpn[index] == '/' && operand.second == 0)
				throw " : division by zero";
			switch (rpn[index])
			{
			case ('+') : resault = operand.first + operand.second; break;
			case ('-') : resault = operand.first - operand.second; break;
			case ('*') : resault = operand.first * operand.second; break;
			default : resault = operand.first / operand.second; break;
			}
			Stack.push(resault);
		}
	}
	if (Stack.size() == 1)
		std::cout << Stack.top() << std::endl;
	else
		throw "";
}