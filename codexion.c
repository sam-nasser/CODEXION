int compile(time_to_compile)
{
    int current_time;

    current_time = settimeofday();
    if (current_time < 0)
        return (-1);
    if (time_to_compile > current_time)
        return (-1);


}