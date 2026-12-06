#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>

int main()
{
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    int people;
    long long step;
    scanf("%d %lld", &people, &step);

    long long curr_people = 0;
    for (int i = 2; i <= people; ++i)
        curr_people = (curr_people + step) % i;

    printf("%lld", curr_people + 1);
    return 0;

}