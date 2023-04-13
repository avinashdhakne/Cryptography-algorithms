#include <iostream>
#include <vector>
#include <map>
#include <fstream>
#include <bitset>
#include <algorithm>

using namespace std;

class MD5
{

private:
    int const BLOCK_SIZE = 512;
    int SIZE_LENGTH = 64;

    string A = "67452301";
    string B = "efcdab89";
    string C = "98badcfe";
    string D = "10325476";

    bool binary_message_digest = false;

    vector<string> digest = {
        "67452301",
        "efcdab89",
        "98badcfe",
        "10325476",
    };

    vector<int> shift = {7, 12, 17, 22, 7, 12, 17, 22, 7, 12, 17, 22, 7, 12, 17, 22, 5, 9, 14, 20, 5, 9, 14, 20, 5, 9, 14, 20, 5, 9, 14, 20, 4, 11, 16, 23, 4, 11, 16, 23, 4, 11, 16, 23, 4, 11, 16, 23, 6, 10, 15, 21, 6, 10, 15, 21, 6, 10, 15, 21, 6, 10, 15, 21};

    vector<string> T = {"d76aa478", "e8c7b756", "242070db", "c1bdceee",
                        "f57c0faf", "4787c62a", "a8304613", "fd469501",
                        "698098d8", "8b44f7af", "ffff5bb1", "895cd7be",
                        "6b901122", "fd987193", "a679438e", "49b40821",
                        "f61e2562", "c040b340", "265e5a51", "e9b6c7aa",
                        "d62f105d", "02441453", "d8a1e681", "e7d3fbc8",
                        "21e1cde6", "c33707d6", "f4d50d87", "455a14ed",
                        "a9e3e905", "fcefa3f8", "676f02d9", "8d2a4c8a",
                        "fffa3942", "8771f681", "6d9d6122", "fde5380c",
                        "a4beea44", "4bdecfa9", "f6bb4b60", "bebfbc70",
                        "289b7ec6", "eaa127fa", "d4ef3085", "04881d05",
                        "d9d4d039", "e6db99e5", "1fa27cf8", "c4ac5665",
                        "f4292244", "432aff97", "ab9423a7", "fc93a039",
                        "655b59c3", "8f0ccc92", "ffeff47d", "85845dd1",
                        "6fa87e4f", "fe2ce6e0", "a3014314", "4e0811a1",
                        "f7537e82", "bd3af235", "2ad7d2bb", "eb86d391"};

public:
    map<char, string> hex_to_binary_dict{
        {'0', "0000"}, {'1', "0001"}, {'2', "0010"}, {'3', "0011"}, {'4', "0100"}, {'5', "0101"}, {'6', "0110"}, {'7', "0111"}, {'8', "1000"}, {'9', "1001"}, {'a', "1010"}, {'b', "1011"}, {'c', "1100"}, {'d', "1101"}, {'e', "1110"}, {'f', "1111"}};

    map<string, char> binary_to_hex_dict{
        {"0000", '0'}, {"0001", '1'}, {"0010", '2'}, {"0011", '3'}, {"0100", '4'}, {"0101", '5'}, {"0110", '6'}, {"0111", '7'}, {"1000", '8'}, {"1001", '9'}, {"1010", 'a'}, {"1011", 'b'}, {"1100", 'c'}, {"1101", 'd'}, {"1110", 'e'}, {"1111", 'f'}};

    string binary_to_hex(string str)
    {
        string result;
        for (int i = 0; i < str.size(); i += 4)
            result.push_back(binary_to_hex_dict[str.substr(i, 4)]);

        return result;
    }

    string hex_to_binary(string str)
    {
        string result;
        for (auto i : str)
            result += hex_to_binary_dict[i];

        return result;
    }
    // convert the intergers into binary string: constrain int must be 0 - 127
    string int_to_binary(int num)
    {
        if (num < 0 || num > 127)
            cout << "ERROR: input ASCII value is large.";

        string result = "00000000";
        for (int i = 0; i < 8; i++)
        {
            if (num & (1 << i))
                result[8 - i - 1] = '1';
        }
        return result;
    }

    // convert string to its respective ASCII value's binary representation
    string string_to_binary(string str)
    {
        string result;
        for (auto i : str)
            result += int_to_binary(int(i));
        return result;
    }

    // make string to specific length
    string string_of_length(string str, int length)
    {
        int extra_length = length - str.size();
        string temp(extra_length, '0');
        str = str + temp;
        return str;
    }

    string binary_string_addition(string a, string b)
    {
        if (a.size() != b.size())
        {
            cout << "DIVISION ERROR" << endl;
        }
        string result(a.size(), '0');
        int carry = 0;
        for (int i = a.size() - 1; i >= 0; i--)
        {
            int a1 = a[i] - '0';
            int b1 = b[i] - '0';

            if (!carry)
                if (a1 && b1)
                {
                    result[i] = '0';
                    carry = 1;
                }
                else if (!a1 && !b1)
                {
                    result[i] = '0';
                    carry = 0;
                }
                else
                {
                    result[i] = '1';
                    carry = 0;
                }
            else
            {
                if (a1 && b1)
                {
                    result[i] = '1';
                    carry = 1;
                }
                else if (!a1 && !b1)
                {
                    result[i] = '1';
                    carry = 0;
                }
                else
                {
                    result[i] = '0';
                    carry = 1;
                }
            }
        }
        return result;
    }

    // Functions
    string F(string b, string c, string d)
    {
        int str_length = b.size();
        if (str_length != c.size() || str_length != d.size())
        {
            cout << "FUNCTION ERROR: String length not matching";
        }

        bitset<32> b1(b), c1(c), d1(d), result;

        result = (b1 & c1) | ((~b1) & d1);
        return result.to_string();
    }

    string G(string b, string c, string d)
    {
        int str_length = b.size();
        if (str_length != c.size() || str_length != d.size())
        {
            cout << "FUNCTION ERROR: String length not matching";
        }

        bitset<32> b1(b), c1(c), d1(d), result;

        result = (b1 & d1) | (c1 & (~d1));
        return result.to_string();
    }

    string H(string b, string c, string d)
    {
        int str_length = b.size();
        if (str_length != c.size() || str_length != d.size())
        {
            cout << "FUNCTION ERROR: String length not matching";
        }

        bitset<32> b1(b), c1(c), d1(d), result;

        result = b1 ^ c1 ^ d1;
        return result.to_string();
    }

    string I(string b, string c, string d)
    {
        int str_length = b.size();
        if (str_length != c.size() || str_length != d.size())
        {
            cout << "FUNCTION ERROR: String length not matching";
        }

        bitset<32> b1(b), c1(c), d1(d), result;

        result = c1 ^ (b1 | (~d1));
        return result.to_string();
    }

    void data_padding(string &data)
    {
        int data_length = data.size();
        int last_block_length = data_length % 512;

        // unlike SHA here padding is after length
        string length_block = string_of_length(int_to_binary(data_length), 64);

        // add padding to the data
        if (last_block_length < 448)
        {
            string padding(448 - last_block_length - 1, '0');
            data += "1";
            data += padding;
        }
        else if (last_block_length > 448)
        {
            string temp_padding(512 - last_block_length + 448 - 1, '0');
            data += "1";
            data += temp_padding;
        }

        // add length block
        data += length_block;
    }

    string shift_binary_by(string str, int shift)
    {
        int str_length = str.size();
        string result(str_length, '0');
        for (int i = 0; i < str_length; i++)
            result[i] = str[(i + shift) % str_length];
        return result;
    }

    void process_block(string &A, string &B, string &C, string &D, vector<string> input, string constant, int index)
    {
        int option = index / 16;

        /*
                cout << "\nINDEX: " << index << endl;
                cout << A.size() << " " << B.size() << " " << C.size() << " " << D.size() << " " << input.size() << " " << constant.size() << endl;

                bitset<32> AA(A);
                cout << "A: " << AA.to_ulong() << endl;
                bitset<32> BB(B);
                cout << "B: " << BB.to_ulong() << endl;
                bitset<32> CC(C);
                cout << "C: " << CC.to_ulong() << endl;
                bitset<32> DD(D);
                cout << "D: " << DD.to_ulong() << endl;
        */

        string operation;

        // J is index for input selection
        int j;

        if (option == 0)
        {
            operation = F(B, C, D);
            j = index;
        }
        if (option == 1)
        {
            operation = G(B, C, D);
            j = ((index * 5) + 1) % 16;
        }
        if (option == 2)
        {
            operation = H(B, C, D);
            j = ((index * 3) + 5) % 16;
        }
        if (option == 3)
        {
            operation = I(B, C, D);
            j = (index * 7) % 16;
        }

        string A1, B1, C1, D1;

        A1 = D;
        C1 = B;
        D1 = C;
        /*
                bitset<32> AA1(operation);
                cout << "ANS : " << AA1.to_ulong() << endl;
                bitset<32> BB1(constant);
                cout << "KEY : " << BB1.to_ulong() << endl;
                bitset<32> CC1(input[j]);
                cout << "INPUT : " << CC1.to_ulong() << endl;
                cout << "Shift: " << shift[index] << endl;
        */
        string temp_B = binary_string_addition(operation, A);
        temp_B = binary_string_addition(temp_B, input[j]);
        temp_B = binary_string_addition(temp_B, constant);
        temp_B = shift_binary_by(temp_B, shift[index]);
        temp_B = binary_string_addition(temp_B, B);
        B1 = temp_B;

        A = A1;
        B = B1;
        C = C1;
        D = D1;

        /*
                bitset<32> AA12(A);
                cout << "A: " << AA12.to_ulong() << endl;
                bitset<32> BB12(B);
                cout << "B: " << BB12.to_ulong() << endl;
                bitset<32> CC12(C);
                cout << "C: " << CC12.to_ulong() << endl;
                bitset<32> DD12(D);
                cout << "D: " << DD12.to_ulong() << endl;
                cout << "------" << endl;
        */
    }

    void initialize_massage_digest()
    {
        if (!binary_message_digest)
        {
            A = hex_to_binary(A);
            B = hex_to_binary(B);
            C = hex_to_binary(C);
            D = hex_to_binary(D);
/*
            cout << A << endl;
            cout << B << endl;
            cout << C << endl;
            cout << D << endl;
*/
            binary_message_digest = true;
        }
    }

    void process_chuck(string &data)
    {
        vector<string> W(16);
        int start, index;

        // data should be in little endian format
        for (start = 0, index = 0; start < data.size(); start += 32, index++)
        {
            W[index] = data.substr(start, 32);
            vector<string> temp;
            for (int i = 0; i < 32; i += 8)
                temp.push_back(W[index].substr(i, 8));

            reverse(temp.begin(), temp.end());

            string little_endian;
            for (auto byte : temp)
                little_endian += byte;

            W[index] = little_endian;
        }

/*
        for (int i = 0; i < W.size(); i++)
        {
            bitset<32> temp(W[i]);
            cout << "Input " << i << " : " << temp.to_ulong() << " " << W[i] << endl;
        }
*/
        initialize_massage_digest();
        for (int i = 0; i < 64; i++)
        {
            process_block(A, B, C, D, W, hex_to_binary(T[i]), i);
        }
    }

    void add_digest_to_ans(string &a, string &b, string &c, string &d)
    {
        a = binary_string_addition(hex_to_binary(digest[0]), a);
        b = binary_string_addition(hex_to_binary(digest[1]), b);
        c = binary_string_addition(hex_to_binary(digest[2]), c);
        d = binary_string_addition(hex_to_binary(digest[3]), d);
    }

    void convert_to_big_endian(string &str)
    {
        vector<string> temp;
        for (int i = 0; i < str.size(); i += 8)
            temp.push_back(str.substr(i, 8));

        reverse(temp.begin(), temp.end());

        string big_endian;

        for (auto byte : temp)
            big_endian += byte;

        str = big_endian;
    }

    void encrypt()
    {
        fstream ip_file("input.txt");
        fstream op_file("output.txt");

        string ip_text;
        string ip_data;

        while (getline(ip_file, ip_text))
        {
            ip_data += string_to_binary(ip_text);
        }

        data_padding(ip_data);

        int start = 0;

        while (start < ip_data.size())
        {
            string block = ip_data.substr(start, 512);
            process_chuck(block);
            start += 512;
        }

        add_digest_to_ans(A, B, C, D);

        convert_to_big_endian(A);
        convert_to_big_endian(B);
        convert_to_big_endian(C);
        convert_to_big_endian(D);

        bitset<32> tempA(A);
        cout << "A: " << tempA.to_ulong() << endl;
        bitset<32> tempB(B);
        cout << "B: " << tempB.to_ulong() << endl;
        bitset<32> tempC(C);
        cout << "C: " << tempC.to_ulong() << endl;
        bitset<32> tempD(D);
        cout << "D: " << tempD.to_ulong() << endl;

        string result = binary_to_hex(A + B + C + D);
        cout << "MD5 HASH: " << result << endl;
    }
};
int main()
{
    MD5 obj;
    obj.encrypt();

    return 0;
}