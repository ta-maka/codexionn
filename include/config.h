#ifndef CONFIG_H
# define CONFIG_H

# include "codexion.h"

int	parse_args(int argc, char **argv, t_config *config);
int	validate_config(const t_config *config);

#endif
