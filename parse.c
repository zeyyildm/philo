#include "philo.h"


//argüman parse için

//pozitif tam sayı olmalı
//int taşmaması olmamalı
//boş string olmamalı

static int ft_atoi(const char *ptr)
{
    int sign;
    int result;

    sign = 1;
    result = 0;
    while(*ptr == 32 || (*ptr >= 9 && *ptr <= 13))
        ptr++;
    
    if(*ptr == '-' || *ptr == '+')
    {
        if(*ptr == '-')
            sign = -1;
        ptr++;
    }
    while(*ptr >= '0' && *ptr <= '9')
    {
        result = result * 10 + (*ptr - '0');
        ptr++;
    }
    return(result * sign);
}

static int is_digit(char c)
{
    if(c >='0' && c <= '9')
        return(1);
    return(0);
}
static long ft_atol(const char *ptr)
{
    long result;

    result = 0;
    while (*ptr >= '0' && *ptr <= '9')
    {
        result = result * 10 + (*ptr - '0');
        ptr++;
    }
    return (result);
}

static int is_valid(char *s)
{
    int i;

    i = 0;
    if(s[0] == '\0')
        return(0);
    if(s[0] == '+') //eğer başta artı varsa onu atla
        i++;
    if(s[i] == '\0')
        return(0); //kullanıcı sadece + verirse patlamasın diye
    while(s[i] != '\0')
    {
        if(s[i] == ' ' || !is_digit(s[i]))
            return(0);
        i++;
    }
    if(ft_atoi(s) < 1)
        return(0);
    if (ft_atol(s) > 2147483647 || ft_atol(s) < 1)
        return (0);
    return(1);
}

int arg_parser(int ac, char **av) //genel parse kontrolü burada yapılacak
{
    int i;

    i = 1;
    if(ac != 5 && ac != 6)
        return(1);
    while(i < ac)
    {
        if(!is_valid(av[i]))
            return(1);
        i++;
    }
    return(0);
}