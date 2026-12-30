# C++ Log Analyzer

The program accepts a log file path as a command-line argument, opens the file, parses and inspects it line by line. When a detection rule is triggered, the corresponding alert is stored as a member of that rule. The `main()` function can easily be customized to configure which rules are enabled and how the resulting alerts are printed.


## Detection Behavior

Each detection rule runs independently against every parsed `LogEvent` and stores its own alerts internally.

- **SSH Brute-Force (`sshd`):** Failed authentication attempts are tracked by source **IP address**. Once an IP reaches the configured failure threshold, a `[HIGH]` alert is recorded for that rule with the total attempt count.
- **Sudo Abuse (`sudo`):** Each matching authentication failure is recorded individually as a `[MEDIUM]` alert within the sudo rule, preserving the host, timestamp, and original message.

> **Note:** Currently supports Linux syslog-format logs (`sshd` and `sudo`) with **IPv4** addresses only.


## Usage

1. Clone the repo:
```bash
git clone https://github.com/darius-ne/cpp-log-analyzer
cd cpp-log-analyzer
```

2. Build 
```bash
cmake -S . -B build
cmake --build build
```

3. Run
```bash
./build/log_analyzer <path/to/logfile>
```

### Example Output

`sample.log`:
```
Jan 13 12:48:01 Bob sshd-session[3932]: Failed password for invalid user u0_a342 from 192.168.0.207 port 47602 ssh2
Jan 13 12:48:45 Bob sshd-session[3932]: Failed password for invalid user u0_a342 from 192.168.0.207 port 47602 ssh2
Jan 13 12:49:16 Bob sshd-session[3932]: Failed password for invalid user u0_a342 from 192.168.0.207 port 47602 ssh2
Jan 13 12:52:44 Bob sudo[4060]: pam_unix(sudo:auth): authentication failure; logname=Bob uid=1000 euid=0 tty=/dev/pts/0 ruser=servera rhost=  user=Bob
```
```
$ log_analyzer sample.log
[MEDIUM] Sudo abuse on Bob at Jan 13 12:52:44: pam_unix(sudo:auth): authentication failure; logname=Bob uid=1000 euid=0 tty=/dev/pts/0 ruser=servera rhost=  user=Bob
[HIGH] SSH brute-force detected from 192.168.0.207 (3 failed attempts)
```

## TODO
- Add IPv6 regex support
- Add broader detection rules
