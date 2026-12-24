function build_library
%BUILD_LIBRARY Build the C++ flight software and show where the library is.
% If MATLAB uses MinGW on Windows, configure once in a terminal instead with
%   cmake -S . -B build/matlab -DSKYGUARD_BUILD_TESTS=OFF -G "MinGW Makefiles"
% and then run this function.

root = fileparts(fileparts(fileparts(mfilename("fullpath"))));
buildFolder = fullfile(root, "build", "matlab");

% Unload the old library, otherwise Windows will not let it be replaced.
clear mex %#ok<CLMEX>

runCommand(sprintf('cmake -S "%s" -B "%s" -DCMAKE_BUILD_TYPE=Release -DSKYGUARD_BUILD_TESTS=OFF', ...
    root, buildFolder));
runCommand(sprintf('cmake --build "%s" --config Release', buildFolder));

files = dir(fullfile(buildFolder, "**", "*skyguard.*"));
[~, ~, extensions] = fileparts(string({files.name}));
files = files(ismember(extensions, [".dll", ".lib", ".a", ".so", ".dylib"]));
paths = unique(fullfile(string({files.folder}), string({files.name})));
fprintf("Built: %s\n", paths);
end

function runCommand(command)
status = system(command, "-echo");
if status ~= 0
    error("skyguard:buildFailed", "This command failed: %s", command);
end
end
