# minishell

A small Bash-like shell written in C as part of the 42 curriculum. It reads a command line, parses it, and executes it, handling pipes, redirections, variables and signals.

## Features

- Interactive prompt with command history (`readline`)
- Quotes (`'` and `"`) and `$VAR` / `$?` expansion
- Pipes `|`
- Redirections `<`, `>`, `>>` and heredoc `<<`
- Built-ins: `echo`, `cd`, `pwd`, `export`, `unset`, `env`, `exit`
- Runs external commands using `PATH`
- Signal handling (`Ctrl-C`, `Ctrl-D`, `Ctrl-\`)
- Syntax error detection and exit status handling

## Build & Run

Requires `cc`, `make` and the `readline` library.

```bash
sudo apt install libreadline-dev   # if missing
git clone https://github.com/songul24/minishell.git
cd minishell
make
./minishell
```

## Example

```bash
minishell$ echo "Hello $USER" | tr a-z A-Z > out.txt
minishell$ cat << EOF | grep mini
> minishell
> EOF
minishell$ export NAME=42 && echo $NAME
```

## Project structure

```
lexification/   tokenizing input & syntax errors
expansion/      variable expansion & quote removal
parsing/        command structures, redirections, heredoc, signals
execution/      built-ins, pipes, redirections, execve
libft/          custom C library
```

## Author

Made by [machaouk](https://github.com/songul24) and zelgharb as part of the 42 curriculum.
