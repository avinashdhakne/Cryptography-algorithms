#include <iostream>
#include <fstream>
#include <vector>
#include <bitset>
#include <map>
#include <math.h>
#include <sstream>

using namespace std;

/*
1. should message length be in binary to  char?
*/

class SHA
{
private:
    int block_size = 512;
    int length_size = 64;

    // initialize message digest
    string A = "67452301";
    string B = "efcdab89";
    string C = "98badcfe";
    string D = "10325476";
    string E = "c3d2e1f0";

    vector<string> digest = {"67452301", "efcdab89", "98badcfe", "10325476", "c3d2e1f0"};

    // define constants
    vector<string> K = {"5a827999", "6ed9eba1", "8f1bbcdc", "ca62c1d6"};

    bool binary_message_digest = false;
    bool binary_constants = false;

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
        str = temp + str;
        return str;
    }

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

        result = b1 ^ c1 ^ d1;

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

        result = (b1 & c1) | (c1 & d1) | (b1 & d1);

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

        result = b1 ^ c1 ^ d1;

        return result.to_string();
    }

    // string binary_string_addition(string a, string b){
    //     int a1 = binaryToInt(a);
    //     int b1 = binaryToInt(b);

    //     int result = a1 + b1;
    //     return int_to_binary(result);
    // }

    // add padding to the data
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

    void data_padding(string &data)
    {
        int data_length = data.size();
        int last_block_length = data_length % 512;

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

    void initialize_massage_digest()
    {
        if (!binary_message_digest)
        {
            A = hex_to_binary(A);
            B = hex_to_binary(B);
            C = hex_to_binary(C);
            D = hex_to_binary(D);
            E = hex_to_binary(E);
            binary_message_digest = true;
        }
    }

    void initialize_constants()
    {
        if (!binary_constants)
        {
            for (auto &constant : K)
                constant = hex_to_binary(constant);

            binary_constants = true;
        }
    }

    string shift_binary_by(string str, int shift)
    {
        int str_length = str.size();
        string result(str_length, '0');
        for (int i = 0; i < str_length; i++)
            result[i] = str[(i + shift) % str_length];
        return result;
    }

    void process_block(string &A, string &B, string &C, string &D, string &E, string word, int index)
    {
        // cout << "\n\n Index " << (index % 20) << " : " << (index % 16) << "\n";
        // bitset<32> tempA(A);
        // cout << "A: " << tempA.to_ulong() << endl;
        // bitset<32> tempB(B);
        // cout << "B: " << tempB.to_ulong() << endl;
        // bitset<32> tempC(C);
        // cout << "C: " << tempC.to_ulong() << endl;
        // bitset<32> tempD(D);
        // cout << "D: " << tempD.to_ulong() << endl;
        // bitset<32> tempE(E);
        // cout << "E: " << tempE.to_ulong() << endl;

        string A1, B1, C1, D1, E1;
        int option = index / 20;

        string operation;
        if (option == 0)
            operation = F(B, C, D);
        if (option == 1)
            operation = G(B, C, D);
        if (option == 2)
            operation = H(B, C, D);
        if (option == 3)
            operation = I(B, C, D);

        string temp_A = shift_binary_by(A, 5);

        // bitset<32> M(temp_A);
        // bitset<32> N(K[option]);
        // bitset<32> O(word);
        // bitset<32> P(operation);
        // bitset<32> Q(E);

        E1 = D;
        D1 = C;
        C1 = shift_binary_by(B, 30);
        B1 = A;

        // uint32_t M1 = M.to_ulong();
        // uint32_t N1 = N.to_ulong();
        // uint32_t O1 = O.to_ulong();
        // uint32_t P1 = P.to_ulong();
        // uint32_t Q1 = Q.to_ulong();

        // cout<<"M1 "<<M1<<endl;
        // cout<<"N1 "<<N1<<endl;
        // cout<<"O1 "<<O1<<endl;
        // cout<<"P1 "<<P1<<endl;
        // cout<<"Q1 "<<Q1<<endl;

        // uint32_t A_temp_num = (M1 + N1 + O1 + P1 + Q1);
        // cout<<"ANS "<<Q1<<endl;
        // bitset<32> ans(A_temp_num);
        // A = ans.to_string();

        operation = binary_string_addition(operation, E);   //
        temp_A = binary_string_addition(operation, temp_A); //
        temp_A = binary_string_addition(temp_A, word);
        A1 = binary_string_addition(temp_A, K[option]); //

        // bitset<32> M2(A1);
        // cout << "ANS: " << M2.to_ulong() << endl;

        A = A1;
        B = B1;
        C = C1;
        D = D1;
        E = E1;

        // bitset<32> tempA1(A);
        // cout << "A: " << tempA1.to_ulong() << endl;
        // bitset<32> tempB1(B);
        // cout << "B: " << tempB1.to_ulong() << endl;
        // bitset<32> tempC1(C);
        // cout << "C: " << tempC1.to_ulong() << endl;
        // bitset<32> tempD1(D);
        // cout << "D: " << tempD1.to_ulong() << endl;
        // bitset<32> tempE1(E);
        // cout << "E: " << tempE1.to_ulong() << endl;
    }

    string find_next_ith_word(vector<string> W, int index)
    {
        bitset<32> b(W[index - 16]), c(W[index - 14]), d(W[index - 8]), a(W[index - 3]), result;
        result = a ^ b ^ c ^ d;
        return shift_binary_by(result.to_string(), 1);
    }

    void process_chuck(string &data)
    {
        vector<string> W(80);
        int start, index;
        for (start = 0, index = 0; start < data.size(); start += 32, index++)
            W[index] = data.substr(start, 32);

        for (int i = index; i < W.size(); i++)
            W[i] = find_next_ith_word(W, i);

        // cout << endl;
        // for (int j = 0; j < W.size(); j++)
        // {
        //     bitset<32> tempA(W[j]);
        //     cout << j << " " << tempA.to_ulong() << endl;
        // }

        initialize_massage_digest();
        initialize_constants();
        for (int i = 0; i < 80; i++)
        {
            process_block(A, B, C, D, E, W[i], i);
        }
    }

    void add_digest_to_ans(string &a, string &b, string &c, string &d, string &e)
    {
        a = binary_string_addition(hex_to_binary(digest[0]), a);
        b = binary_string_addition(hex_to_binary(digest[1]), b);
        c = binary_string_addition(hex_to_binary(digest[2]), c);
        d = binary_string_addition(hex_to_binary(digest[3]), d);
        e = binary_string_addition(hex_to_binary(digest[4]), e);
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

        add_digest_to_ans(A, B, C, D, E);

        bitset<32> tempA(A);
        cout << "A: " << tempA.to_ulong() << endl;
        bitset<32> tempB(B);
        cout << "B: " << tempB.to_ulong() << endl;
        bitset<32> tempC(C);
        cout << "C: " << tempC.to_ulong() << endl;
        bitset<32> tempD(D);
        cout << "D: " << tempD.to_ulong() << endl;
        bitset<32> tempE(E);
        cout << "E: " << tempE.to_ulong() << endl;


        string result = binary_to_hex(A + B + C + D + E);
        cout<< "\n SHA ENCRYPTION: ";
        cout<<result;
        cout<<"\n";
    }
};

int main()
{
    SHA obj;
    obj.encrypt();

    return 0;
}