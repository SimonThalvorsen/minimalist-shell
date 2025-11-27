<h1 style="margin-bottom: 0.2em;">SSH - {S}imon{SH}ell</h1>
<sub>*(Not to be confused with SSH, the secure shell)</sub>

A simple shell created as a takehome assignment, written in C.

---

# Features

- **Built-in commands**: `cd`, `ls`, `pwd`, `exit`, `$?` (view last exit code)
- **External program execution**: Fork and execute any system command with respect to path
- **Directory navigation**: Change directories and list contents with color-coded output
- **Exit code tracking**: Check the exit status of the last executed command
- **Run programs in background**: Run programs as a background-process using & at the end of arguments
    - Does not currently have a job-list to show running background-processes, assumes they will exit naturally

## Building

Compile the shell with:

```bash
make
```

## Usage

Run the shell:

```bash
./shell
```

Enter commands as you normally would:

```
$ ls
$ cd src
$ pwd
$ exit
```

Use `$?` to check the exit code of the last command:

```
$ ls asd
"asd": No such file or directory exists.
$ $?
exit code: 1
$ tests/neg1
$ $?
exit code: 255
```

## TODO
- Testing
- Piping output using |

        
