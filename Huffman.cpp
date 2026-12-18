#include <fstream>
#include <string>
#include <iostream>
using namespace std;

class CTNode
{
public:
    int info = 0;
    string chrctrs = " ";
    CTNode* PRight = NULL;
    CTNode* PLeft = NULL;
};

class CNode
{
public:
    string chrctrs = " ";
    int count = 0;
    CNode* PNext = NULL;
    CTNode* PRoot = NULL;
};

class CBSTree
{
public:
    CTNode* PRoot;

    CBSTree()
    {
        PRoot = NULL;
    }

    ~CBSTree()
    {
        CTNode* PTrav = PRoot;
        if (PTrav == NULL)
        {
            return;
        }
        Display(PTrav->PLeft);
        delete PTrav;
        Display(PTrav->PRight);
        delete PTrav;
    }

    void Insert(CTNode* Pnn)
    {
        if (PRoot == NULL)
        {
            PRoot = Pnn;
        }
        else
        {
            CTNode* PB = NULL;
            CTNode* PTrav = PRoot;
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

    void Display(CTNode* PTrav)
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
    CNode* PHead;

    CSList()
    {
        PHead = NULL;
    }

    ~CSList()
    {
        CNode* PTrav;
        PTrav = PHead;
        while (PHead != NULL)
        {
            PHead = PTrav->PNext;
            PTrav->PNext = NULL;
            delete PTrav;
            PTrav = PHead;
        }
    }

    void Insert(CNode* Pnn)
    {
        CNode* PTrav = PHead;
        CNode* PB = NULL;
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

void GenerateBinary(CTNode* node, string code, ofstream& writefile)
{
    if (node == NULL)
    {
        return;
    }
    if (node->PLeft == NULL && node->PRight == NULL)
    {
        writefile << node->chrctrs << "," << code << endl;
        return;
    }
    GenerateBinary(node->PLeft, code + "0", writefile);
    GenerateBinary(node->PRight, code + "1", writefile);
}

int main()
{
    int f = 0, ct = 0;
    CNode* PTrav;
    // CTNode *PTemp;
    CNode* PB;
    CSList SL;

    // Create a text string, which is used to output the text file
    string myText;
    // char chrctr;

    // initialize the text file
    ifstream MyReadFile;
    // open the text file
    MyReadFile.open("file.txt");

    // check if the file is open
    if (MyReadFile.is_open())
    {
        string temp;
        cout << "File is Open" << endl;

        // Use a while loop together with the getline() function to read the file
        // line by line
        while (getline(MyReadFile, myText)) // file
        {
            /////////// Edit to make it get read chrctr by chrctr and check whether
            /// repeated if yes increase freq. else add each to list using cnode
            for (int i = 0; i < myText.length(); i++) // line
            {
                temp = myText[i];
                for (int j = 0; j < temp.length(); j++) // chrctr
                {
                    ct = 0;
                    f = 0;
                    PTrav = SL.PHead;
                    PB = NULL;
                    while (PTrav != NULL)
                    {
                        for (int k = 0; k < PTrav->chrctrs.length(); k++)
                        {
                            if (temp[j] == PTrav->chrctrs[k])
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
                        CNode* pnn = new CNode;
                        pnn->PNext = NULL;
                        pnn->chrctrs = temp[j];
                        pnn->count = 1;
                        SL.Insert(pnn);
                    }
                    // PTrav = SL.PHead;
                    // while (PTrav != NULL) // Checking if this chrctr in this line was
                    // already counted to prevent recounting it
                    // {
                    //     for (int l = 0; l < PTrav->chrctrs[l]; l++)
                    //     {
                    //         if (PTrav->chrctrs[l] == temp[j])
                    //         {
                    //             b = 1;
                    //             break;
                    //         }
                    //         else
                    //         {
                    //             b = 0;
                    //         }
                    //     }
                    //     if (b == 1)
                    //     {
                    //         break;
                    //     }
                    // }
                    // if (b == 1)
                    // {
                    //     break;
                    // }
                    // else
                    // {
                    //     for (int k = 0; k < temp.length(); k++)
                    //     {
                    //         if (temp[k] == temp[j])
                    //         {
                    //             ct++;
                    //         }
                    //     }
                    //     PTrav = SL.PHead;
                    //     PB = NULL;
                    //     while (PTrav != NULL)
                    //     {
                    //         for (int k = 0; k < PTrav->chrctrs.length(); k++)
                    //         {
                    //             if (PTrav->chrctrs[k] == temp[j])
                    //             {
                    //                 f = 1;
                    //                 break;
                    //             }
                    //             else
                    //             {
                    //                 f = 0;
                    //             }
                    //         }
                    //         if (f == 1)
                    //         {
                    //             break;
                    //         }
                    //         PB = PTrav;
                    //         PTrav = PTrav->PNext;
                    //     }
                    //     if (f == 0)
                    //     {
                    //         CNode *pnn = new CNode;
                    //         pnn->PNext = NULL;
                    //         pnn->chrctrs = temp[j];
                    //         pnn->count = 1;
                    //         SL.Insert(pnn);
                    //     }
                    //     else
                    //     {
                    //         PTrav->count += ct;
                    //         if (SL.PHead == PTrav || PB == NULL)
                    //         {
                    //             SL.PHead = PTrav->PNext;
                    //         }
                    //         else
                    //         {
                    //             PB->PNext = PTrav->PNext;
                    //         }
                    //         PTrav->PNext = NULL;
                    //         SL.Insert(PTrav);
                    //     }
                    // }
                    // cout << chrctr << endl;
                }
                temp.clear();
            }
        }
    }

    // Close the file
    MyReadFile.close();

    ////////////////// ^ putting the characters into a list from the file
    //////////// Huffman algorithm
    CNode* PTrv = SL.PHead;
    while (PTrv != NULL && PTrv->PNext != NULL)
    {
        CNode* Pnn = new CNode;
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
    // WRITE TO FILE
    ofstream writefile;
    // ofstream- This class describes an output stream. It is used to create files
    // and to write data to files.
    // writefile.open("file.txt",ios::app);
    writefile.open("filenew.txt");
    // check if the file is open + WRITE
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
    return 0;
}
