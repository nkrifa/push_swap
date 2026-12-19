


#include "push.h"
double	ft_disorder(t_pile *pile)
{
	t_pile	*cur;
	t_pile	*tmp;
	double		error;
    double     peer;

	cur = pile;
    error = 0;
    peer = 0;
	while (cur)
	{
		tmp = cur->next;
		while (tmp)
		{
			if (tmp->value < cur->value)
				error++;
            peer++;
			tmp = tmp->next;
		}
		cur = cur->next;
	}
    if (peer == 0)
        return(0);
    return(error / peer);
}