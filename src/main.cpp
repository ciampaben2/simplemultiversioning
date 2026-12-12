#include <iostream>
#include <string>

#include "../include/enums.hpp"
#include "../include/classes.hpp"
#include "../include/fileio.hpp"
#include "../include/configparse.hpp"
#include "../include/compile.hpp"
#include "../include/filegen.hpp"

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::string_view exec_name = (argc >= 1) ? argv[0] : "smv";
        std::clog << "invalid arguments\nusage: " << exec_name << " <path_to_config_file>\n";
        return MainExitCode::InvalidArgs;
    }

    ErrCode err;
    FileErrCode f_err;
    
    std::string config_file_contents;
    f_err = readTextFile(config_file_contents, argv[1]);
    switch (f_err) {
        case FileErrCode::Success:
            break;
        case FileErrCode::DoesNotExist:
            std::clog << "config file '" << argv[1] << "' does not exist\n";
            return MainExitCode::CouldNotReadConfigFile;
        case FileErrCode::FileTooLarge:
            std::clog << "config file '" << argv[1] << "' is larger than the maximum file size of " << config_file_contents.max_size() << " bytes\n";
            return MainExitCode::CouldNotReadConfigFile;
        case FileErrCode::CouldNotOpen:
            std::clog << "config file '" << argv[1] << "' exists but could not be opened\n";
            return MainExitCode::CouldNotReadConfigFile;
        case FileErrCode::CouldNotRead:
            std::clog << "config file '" << argv[1] << "' could be opened but could not be read\n";
            return MainExitCode::CouldNotReadConfigFile;
        case FileErrCode::CouldNotClose:
            std::clog << "config file '" << argv[1] << "' could be read but could not be closed\n";
            return MainExitCode::CouldNotReadConfigFile;
        case FileErrCode::CouldNotCheckPath:
            std::clog << "could not check whether or not confile file '" << argv[1] << "' exists\n";
            return MainExitCode::CouldNotReadConfigFile;
        case FileErrCode::CouldNotCheckSize:
            std::clog << "could not check size of config file '" << argv[1] << "'\n";
            return MainExitCode::CouldNotReadConfigFile;
        default:
            break;
    }

    err = goToDirectoryOfAFile(argv[1]);
    if (err) {
        std::clog << "could not change current directory to that of the config file\n";
        return MainExitCode::CouldNotChangeDir;
    }

    OverallConfig cfg;
    err = parseConfig(cfg, config_file_contents);
    if (err) {
        std::clog << "could not parse config file '" << argv[1] << "'\n";
        return MainExitCode::CouldNotParseConfigFile;
    }
    
    err = compile(cfg);
    if (err) {
        std::clog << "failed to compile smv config '" << argv[1] << "'\n";
        return MainExitCode::CouldNotCompile;
    }
    
    std::string header;
    std::string source;
    std::clog << "generating smv files\n";
    err = generateFiles(cfg, header, source);
    if (err) {
        
    }

    f_err = writeTextFile(cfg.output_header_path, header);
    switch (f_err) {
        case FileErrCode::Success:
            break;
        case FileErrCode::CouldNotOpen:
            std::clog << "could not open output file '" << cfg.output_header_path << "' for writing\n"; 
            return MainExitCode::CouldNotWriteOutput;
        case FileErrCode::CouldNotWrite:
            std::clog << "output file '" << cfg.output_header_path << "' could be opened but could not be written\n"; 
            return MainExitCode::CouldNotWriteOutput;
        case FileErrCode::CouldNotClose:
            std::clog << "output file '" << cfg.output_header_path << "' could be written but could not be closed\n"; 
            return MainExitCode::CouldNotWriteOutput;
        default:
            break;
    }

    f_err = writeTextFile(cfg.output_source_path, source);
    switch (f_err) {
        case FileErrCode::Success:
            break;
        case FileErrCode::CouldNotOpen:
            std::clog << "could not open output file '" << cfg.output_source_path << "' for writing\n"; 
            return MainExitCode::CouldNotWriteOutput;
        case FileErrCode::CouldNotWrite:
            std::clog << "output file '" << cfg.output_source_path << "' could be opened but could not be written\n"; 
            return MainExitCode::CouldNotWriteOutput;
        case FileErrCode::CouldNotClose:
            std::clog << "output file '" << cfg.output_source_path << "' could be written but could not be closed\n"; 
            return MainExitCode::CouldNotWriteOutput;
        default:
            break;
    }

    return MainExitCode::Success;
}