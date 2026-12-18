#include <iostream>
#include <string>
using namespace std;
string divide(string dividend, string divisor)
{
	int n = dividend.length();
	int m = divisor.length();
	for (int i = 0; i < n; i++)
	{
		if (dividend[i] == '1')
		{
			if (n - i < m)
				break;
			for (int j = 0; j < m; j++)
			{
				dividend[i + j] =
				    (dividend[i + j] == divisor[j]) ? '0' : '1';
			}
		}
	}
	return dividend.substr(n - m + 1);
}
string encode(string data, string key)
{
	string appendedData = data + string(key.length() - 1, '0');
	string remainder = divide(appendedData, key);
	return data + remainder;
}
bool hasError(string encodedData, string key)
{
	return divide(encodedData, key).find('1') != string::npos;
}
int detectErrorPosition(string encodedData, string key)
{
	for (int i = 0; i < encodedData.length(); i++)
	{
		string temp = encodedData;
		temp[i] = (temp[i] == '0') ? '1' : '0';
		if (!hasError(temp, key))
		{
			return i + 1;
		}
	}
	return -1;
}
int main()
{
	string key, data, encodedData;
	cout << "Enter binary key : ";
	cin >> key;
	cout << "Enter binary data : ";
	cin >> data;
	encodedData = encode(data, key);
	cout << "Encoded data : " << encodedData << endl;
	cout << "Enter binary encoded data : ";
	cin >> encodedData;
	if (hasError(encodedData, key))
	{
		cout << "Error detected in the data." << endl;
		int position = detectErrorPosition(encodedData, key);
		if (position != -1)
		{
			cout << "Error position : " << position << endl;
			cout << "Position is counted from the left." << endl;
			encodedData[position - 1] =
			    (encodedData[position - 1] == '0') ? '1' : '0';
			cout << "Corrected data : " << encodedData << endl;
		}
		else
		{
			cout << "Error position could not be determined." << endl;
			cout << "There may be multiple bit errors." << endl;
		}
	}
	else
		cout << "Data is error free." << endl;
	return 0;
}
