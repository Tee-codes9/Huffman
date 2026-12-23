#include <fstream>
#include <string>
#include <iostream>
using namespace std;

class CTNode
{
public:
    int info = 0;
    string chrctrs = " ";
    CTNode *PRight = NULL;
    CTNode *PLeft = NULL;
};

class CKNode
{
public:
    char chrctr = ' ';
    string code = "";
    int count = 0;
    CKNode *PNext = NULL;
};

class HCode
{
public:
    CKNode *PHead;

    HCode()
    {
        PHead = NULL;
    }

    ~HCode()
    {
        CKNode *PTrav = PHead;
        while (PHead != NULL)
        {
            PHead = PTrav->PNext;
            PTrav->PNext = NULL;
            delete PTrav;
            PTrav = PHead;
        }
    }

    void Attach(CKNode *Pnn)
    {
        CKNode *PTrav = PHead;
        if (PHead == NULL)
        {
            PHead = Pnn;
        }
        else
        {
            while (PTrav->PNext != NULL)
            {
                PTrav = PTrav->PNext;
            }
            PTrav->PNext = Pnn;
        }
    }
};

class CNode
{
public:
    string chrctrs = " ";
    int count = 0;
    CNode *PNext = NULL;
    CTNode *PRoot = NULL;
};

class CBSTree
{
public:
    CTNode *PRoot;

    CBSTree()
    {
        PRoot = NULL;
    }

    void Destroy(CTNode *node)
    {
        if (node == NULL)
        {
            return;
        }
        Destroy(node->PLeft);
        Destroy(node->PRight);
        delete node;
    }

    ~CBSTree()
    {
        Destroy(PRoot);
        PRoot = NULL;
    }

    void Insert(CTNode *Pnn)
    {
        if (PRoot == NULL)
        {
            PRoot = Pnn;
        }
        else
        {
            CTNode *PB = NULL;
            CTNode *PTrav = PRoot;
            while (PTrav != NULL)
            {
                PB = PTrav;
                if (Pnn->info > PTrav->info)
                {
                    PTrav = PTrav->PRight;
                }
                else
                {
                    PTrav = PTrav->PLeft;
                }
            }
            if (Pnn->info > PB->info)
            {
                PB->PRight = Pnn;
            }
            else
            {
                PB->PLeft = Pnn;
            }
        }
    }

    void Display(CTNode *PTrav)
    {
        if (PTrav == NULL)
        {
            return;
        }
        Display(PTrav->PLeft);
        cout << PTrav->info;
        Display(PTrav->PRight);
    }
};

class CSList
{
public:
    CNode *PHead;

    CSList()
    {
        PHead = NULL;
    }

    ~CSList()
    {
        CNode *PTrav;
        PTrav = PHead;
        while (PHead != NULL)
        {
            PHead = PTrav->PNext;
            PTrav->PNext = NULL;
            delete PTrav;
            PTrav = PHead;
        }
    }

    void Insert(CNode *Pnn)
    {
        CNode *PTrav = PHead;
        CNode *PB = NULL;
        while (PTrav != NULL && PTrav->count < Pnn->count)
        {
            PB = PTrav;
            PTrav = PTrav->PNext;
        }
        if (PB == NULL)
        {
            PHead = Pnn;
            Pnn->PNext = PTrav;
        }
        else
        {
            PB->PNext = Pnn;
            Pnn->PNext = PTrav;
        }
    }
};

void GenerateBinary(CTNode *node, string code, ofstream &writefile)
{
    if (node == NULL)
    {
        return;
    }
    if (node->PLeft == NULL && node->PRight == NULL)
    {
        if (node->chrctrs == "\n")
        {
            writefile << "\\n," << code << endl;
        }
        else
        {
            writefile << node->chrctrs << "," << code << endl;
        }
        return;
    }
    GenerateBinary(node->PLeft, code + "0", writefile);
    GenerateBinary(node->PRight, code + "1", writefile);
}

int main()
{
    int f = 0, ct = 0;
    CNode *PTrav;
    CNode *PB;
    CSList SL;

    string myText;
    string myText2;
    ifstream MyReadFile;
    ifstream MyReadFile2;

    MyReadFile.open("file.txt");
    if (MyReadFile.is_open())
    {
        cout << "File is Open" << endl;
        char ch;
        while (MyReadFile.get(ch)) // file
        {
            if (ch != '\r')
            {
                ct = 0;
                f = 0;
                PTrav = SL.PHead;
                PB = NULL;
                while (PTrav != NULL)
                {
                    for (int k = 0; k < PTrav->chrctrs.length(); k++)
                    {
                        if (ch == PTrav->chrctrs[k])
                        {
                            f = 1;
                            break;
                        }
                    }
                    if (f == 1)
                    {
                        break;
                    }
                    PB = PTrav;
                    PTrav = PTrav->PNext;
                }
                if (f == 1)
                {
                    PTrav->count++;
                    if (SL.PHead == PTrav || PB == NULL)
                    {
                        SL.PHead = PTrav->PNext;
                    }
                    else
                    {
                        PB->PNext = PTrav->PNext;
                    }
                    PTrav->PNext = NULL;
                    SL.Insert(PTrav);
                }
                else
                {
                    CNode *pnn = new CNode;
                    pnn->PNext = NULL;
                    pnn->chrctrs = ch;
                    pnn->count = 1;
                    SL.Insert(pnn);
                }
            }
        }
    }
    MyReadFile.close();
    ////////////////// ^ putting the characters into a list from the file
    //////////// Huffman algorithm
    CNode *PTrv = SL.PHead;
    while (PTrv != NULL && PTrv->PNext != NULL)
    {
        CNode *Pnn = new CNode;
        Pnn->PRoot = new CTNode;
        Pnn->count = PTrv->count + PTrv->PNext->count;
        Pnn->PNext = NULL;
        if (PTrv->PRoot != NULL && PTrv->PNext->PRoot != NULL)
        {
            Pnn->PRoot->info = PTrv->PRoot->info + PTrv->PNext->PRoot->info;
            Pnn->PRoot->PLeft = PTrv->PRoot;
            Pnn->PRoot->PRight = PTrv->PNext->PRoot;
        }
        else ////////
        {
            if (PTrv->PRoot != NULL)
            {
                Pnn->PRoot->PLeft = PTrv->PRoot;
                Pnn->PRoot->PRight = new CTNode;
                Pnn->PRoot->PRight->info = PTrv->PNext->count;
                Pnn->PRoot->PRight->chrctrs = PTrv->PNext->chrctrs;
                Pnn->PRoot->info = Pnn->count;
            }
            else
            {
                if (PTrv->PNext->PRoot != NULL)
                {
                    Pnn->PRoot->PLeft = new CTNode;
                    Pnn->PRoot->PLeft->info = PTrv->count;
                    Pnn->PRoot->PLeft->chrctrs = PTrv->chrctrs;
                    Pnn->PRoot->PRight = PTrv->PNext->PRoot;
                    Pnn->PRoot->info = Pnn->count;
                }
                else
                {
                    Pnn->PRoot->PLeft = new CTNode;
                    Pnn->PRoot->PRight = new CTNode;
                    Pnn->PRoot->info = Pnn->count;
                    Pnn->PRoot->PLeft->info = PTrv->count;
                    Pnn->PRoot->PRight->info = PTrv->PNext->count;
                    Pnn->PRoot->PLeft->chrctrs = PTrv->chrctrs;
                    Pnn->PRoot->PRight->chrctrs = PTrv->PNext->chrctrs;
                }
            }
        }
        SL.PHead = PTrv->PNext->PNext;
        if (PTrv->PNext->PNext != NULL)
        {
            PTrv->PNext->PNext = NULL;
        }
        Pnn->PNext = NULL;
        SL.Insert(Pnn);
        delete PTrv->PNext;
        delete PTrv;
        PTrv = SL.PHead;
    }

    ofstream writefile;
    writefile.open("key.txt");
    if (writefile.is_open())
    {
        cout << "write file is open" << endl;
        writefile << "Chrctr" << "," << "Binary" << endl;
        PTrav = SL.PHead;
        if (PTrav != NULL && PTrav->PRoot != NULL)
        {
            GenerateBinary(PTrav->PRoot, "", writefile);
        }
    }
    writefile.close();
    ///////// Putting codes in list (PHASE 2)
    HCode X;
    MyReadFile.open("key.txt");
    if (MyReadFile.is_open())
    {
        string temp;
        cout << "File is Open" << endl;
        int s = 1;

        while (getline(MyReadFile, myText)) // file
        {
            if (s == 0)
            {
                temp = myText;
                CKNode *pnn = new CKNode;
                for (int j = 0; j < temp.length(); j++) // chrctr
                {
                    if (temp.size() >= 3 && temp[0] == '\\' && temp[1] == 'n' && temp[2] == ',')
                    {
                        pnn->chrctr = '\n';
                        for (int j = 3; j < temp.length(); j++)
                        {
                            pnn->code += temp[j];
                            pnn->count++;
                        }
                        break;
                    }
                    else
                    {
                        if (j == 0)
                        {
                            pnn->chrctr = temp[j];
                        }
                        else
                        {
                            if (temp[j] != ',')
                            {
                                pnn->code += temp[j];
                                pnn->count++;
                            }
                        }
                    }
                }
                X.Attach(pnn);
                temp.clear();
            }
            else
            {
                s = 0;
            }
        }

        writefile.open("cmprsd.txt");
        if (writefile.is_open())
        {
            cout << "write file is open" << endl;

            int found = 0, tct = 7;
            unsigned char tmp = 0;
            unsigned char msk = 1;
            CKNode *PT = X.PHead;
            MyReadFile2.open("file.txt");
            if (MyReadFile2.is_open())
            {
                cout << "file is open";
                char ch2;
                while (MyReadFile2.get(ch2))
                {
                    if (ch2 != '\r')
                    {
                        found = 0;
                        PT = X.PHead;
                        while (PT != NULL)
                        {
                            if (ch2 == PT->chrctr)
                            {
                                found = 1;
                                break;
                            }
                            PT = PT->PNext;
                        }
                        if (found == 1)
                        {
                            for (int k = 0; k < PT->count; k++)
                            {
                                if (tct == -1)
                                {
                                    writefile << tmp;
                                    tmp = 0;
                                    tct = 7;
                                }
                                if (PT->code[k] == '1')
                                {
                                    tmp = tmp | (msk << tct);
                                }
                                tct--;
                            }
                        }
                    }
                }
                if (tct < 7)
                {
                    writefile << tmp;
                }
                MyReadFile2.close();
                writefile.close();
            }
            MyReadFile.close();
        }
    }

    //////////Decrypt
    int found = 0;
    int depth = 0;
    unsigned char tmp = 0;
    unsigned char msk = 1;
    unsigned char bits = 0;
    myText = "";
    string temp = "";
    CKNode *PT;
    writefile.open("decmprsd.txt");
    MyReadFile.open("cmprsd.txt");
    if (MyReadFile.is_open())
    {
        cout << "fopen" << endl;
        if (writefile.is_open())
        {
            cout << "wopen";
            while (getline(MyReadFile, myText)) // file
            {
                for (int i = 0; i < myText.length(); i++) // line
                {
                    temp = myText[i];
                    for (int j = 0; j < temp.length(); j++) // chrctr
                    {
                        tmp = temp[j];
                        for (int k = 7; k >= 0; k--)
                        {
                            bits = bits << 1;
                            if ((tmp & (msk << k)) != 0)
                            {
                                bits = bits | msk;
                            }
                            depth++;
                            found = 0;
                            PT = X.PHead;
                            while (PT != NULL)
                            {
                                if (PT->count == depth)
                                {
                                    unsigned char codeBits = 0;
                                    int l = PT->count - 1;
                                    for (int m = 0; m < PT->count; m++)
                                    {
                                        if (PT->code[m] == '1')
                                        {
                                            codeBits = codeBits | (msk << l);
                                        }
                                        l--;
                                    }
                                    if (bits == codeBits)
                                    {
                                        found = 1;
                                        break;
                                    }
                                }
                                PT = PT->PNext;
                            }
                            if (found == 1)
                            {
                                writefile << PT->chrctr;
                                bits = 0;
                                depth = 0;
                            }
                        }
                    }
                    temp.clear();
                }
            }
        }
    }
    MyReadFile.close();
    writefile.close();
    return 0;
}
