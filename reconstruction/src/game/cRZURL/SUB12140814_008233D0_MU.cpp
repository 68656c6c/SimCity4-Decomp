//@@block 008233D0
#include "cRZURL.h"
#include <stdio.h>
#include <string.h>
#pragma code_seg(".text$008233D0")
bool cRZURL::MakeURLStringFromComponents()
{
    if (!mParsed)
        ParseFullURL();
    mURL = mScheme;
    mURL += ':';
    if (mSchemeType != 6)
        mURL.append("//");
    if (mUsername.size() != 0 || mPassword.size() != 0) {
        mURL.append(mUsername);
        if (mPassword.size() != 0) {
            mURL += ':';
            mURL.append(mUsername);
        }
        mURL += '@';
    }
    mURL.append(mHost);
    if (mPort) {
        char buf[16];
        sprintf(buf, ":%u", mPort);
        mURL.append(buf);
    }
    mURL.append(mPath);
    mURL.append(mParams);
    mURL.append(mQuery);
    mURL.append(mFragment);
    return true;
}
#pragma code_seg()
// submitted: noratheexplora
