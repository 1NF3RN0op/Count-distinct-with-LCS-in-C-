#include<iostream>
using namespace std;

int length(char s[])
{
    int i=0;
    while(s[i]!='\0')
        {
            i++;
        }
    return i;
}

int countLCS(char a[], char b[])
{
    int n=length(a);
    int m=length(b);

    int dp[201][201];
    int cnt[201][201];

    for(int i=0;i<=n;i++)
    {
        for(int j=0;j<=m;j++)
        {
            dp[i][j]=0;
            cnt[i][j]=1;
        }
    }

    for(int i=1;i<=n;i++)
    {
        for(int j=1;j<=m;j++)
        {
            if(a[i-1]==b[j-1])
            {
                dp[i][j]=dp[i-1][j-1]+1;
                cnt[i][j]=cnt[i-1][j-1];
            }
            else
            {
                if(dp[i-1][j] > dp[i][j-1])
                {
                    dp[i][j]=dp[i-1][j];
                    cnt[i][j]=cnt[i-1][j];
                }
                else if(dp[i][j-1] > dp[i-1][j])
                {
                    dp[i][j]=dp[i][j-1];
                    cnt[i][j]=cnt[i][j-1];
                }
                else
                {
                    dp[i][j]=dp[i-1][j];
                    cnt[i][j]=cnt[i-1][j] + cnt[i][j-1];

                    if(dp[i-1][j-1]==dp[i][j])
                        {
                            cnt[i][j] -= cnt[i-1][j-1];
                        }
                }
            }
        }
    }

    if(dp[n][m]==0)
        {
            return 0;
        }

    return cnt[n][m];
}

int main()
{
    char x[200],y[200];

    cout<<"Enter first string: ";
    cin>>x;

    cout<<"Enter second string: ";
    cin>>y;

    cout<<"Distinct LCS count = "<<countLCS(x,y);

    return 0;
}
