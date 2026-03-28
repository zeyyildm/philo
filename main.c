#include "philo.h"

int main(int ac, char **av)
{
    if(arg_parser(ac, av) == 1)
        return(1);
    return(0);
}