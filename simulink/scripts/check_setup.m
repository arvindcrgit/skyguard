function check_setup
%CHECK_SETUP Check that this laptop can build and fly SkyGuard.

report("MATLAB R2026b", matlabRelease.Release == "R2026b", ...
    "Found " + matlabRelease.Release + ". Everyone needs the same release.");

report("Simulink installed", ~isempty(ver("simulink")), ...
    "Add Simulink from the MATLAB Add-On Explorer.");

compiler = mex.getCompilerConfigurations("C++", "Selected");
report("C++ compiler for MATLAB", ~isempty(compiler), ...
    "Install a supported compiler, then run: mex -setup C++");
if ~isempty(compiler)
    fprintf("       %s\n", compiler(1).Name);
end

[status, ~] = system("cmake --version");
report("CMake on the path", status == 0, "Install it from cmake.org and restart MATLAB.");

[status, ~] = system("git --version");
report("Git on the path", status == 0, "Install it from git-scm.com and restart MATLAB.");
end

function report(name, passed, hint)
if passed
    fprintf("OK     %s\n", name);
else
    fprintf("FIX    %s: %s\n", name, hint);
end
end
