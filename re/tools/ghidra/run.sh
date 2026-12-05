#!/bin/sh
# Linux counterpart of run.ps1.
#   run.sh <program> <script> [args]          read-only headless run of one script; prints only script output
#   run.sh --rw <program> <script> [args]     same, but saves changes (ApplyNames)
#   run.sh --import <image.bin> <program>     import a 256 KB image at 0x100000 and run the full analysis
#                                             (SetupEMS3132 -> auto-analysis -> SeedFunctions -> RecoverCode x2)
# Machine-specific paths: override with GHIDRA_HOME / GHIDRA_PROJECTS.
GHIDRA_HOME=${GHIDRA_HOME:-$HOME/tools/ghidra_12.2_PUBLIC}
GHIDRA_PROJECTS=${GHIDRA_PROJECTS:-$HOME/tools/ghidra-projects}
export JAVA_HOME=${JAVA_HOME:-$HOME/tools/jdk-25.0.5.1+2}
export PATH="$JAVA_HOME/bin:$PATH"
HERE=$(cd "$(dirname "$0")" && pwd)
AH="$GHIDRA_HOME/support/analyzeHeadless"
mkdir -p "$GHIDRA_PROJECTS"

if [ "$1" = "--import" ]; then
  img=$2; prog=$3; tmp=${TMPDIR:-/tmp}/recover_$prog.txt
  exec "$AH" "$GHIDRA_PROJECTS" logan_ems3132 -import "$img" -overwrite \
    -loader BinaryLoader -loader-baseAddr 0x100000 -processor C166:CS:LE:16:default \
    -scriptPath "$HERE" -preScript SetupEMS3132.java \
    -postScript SeedFunctions.java -postScript RecoverCode.java "$tmp" -postScript RecoverCode.java "$tmp"
fi

ro=-readOnly
if [ "$1" = "--rw" ]; then ro=; shift; fi
prog=$1; script=$2; shift 2
"$AH" "$GHIDRA_PROJECTS" logan_ems3132 -process "$prog" -noanalysis $ro \
  -scriptPath "$HERE" -postScript "$script" "$@" 2>&1 |
  grep -E "$script>|ERROR" | sed -e "s/^INFO  *$script> //" -e 's/ *(GhidraScript) *$//'
