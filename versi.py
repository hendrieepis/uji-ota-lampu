import subprocess
Import("env")

versi = subprocess.check_output(
    ["git", "describe", "--tags", "--always", "--dirty"], text=True
).strip()
env.Append(CPPDEFINES=[("VERSI", env.StringifyMacro(versi))])
