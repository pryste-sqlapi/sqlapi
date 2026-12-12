#include <stdlib.h>
#include <stdio.h>

#include <iostream>

#include <SQLAPI.h>

int main(int argv, char *argc[])
{
    SAConnection* pConn = new SAConnection();

    try

    {

        SAString sConnect = "test.bedlam@ABO";

        pConn->Connect(sConnect, "", "", SA_SQLServer_Client);

    }
    catch (SAException& x)
    {
        const char* pszBadErrText = x.ErrText().GetUTF8Chars();

        SAString sMsg = x.ErrText();
        printf("Connection Failed  NativeError(%d) Error: %s\n", x.ErrNativeCode(), sMsg.GetUTF8Chars());

        printf("\n\n-------------------\n\n");

        printf("Connection Failed  NativeError(%d) Error: %s\n", x.ErrNativeCode(), x.ErrText().GetUTF8Chars());

        //SAException* pDBException = new SAException(x);  //Copy the exception and pass it up to the caller.

        //throw pDBException;

    }

    return 0;
}
