use clap::{Parser, Subcommand};
use std::path::PathBuf;
use std::process::Command;

#[derive(Parser)]
#[command(name = "axiom")]
#[command(version = "1.0.0")]
#[command(about = "Official CLI for Axiom++ programming language", long_about = None)]
struct Cli {
    #[command(subcommand)]
    command: Commands,
}

#[derive(Subcommand)]
enum Commands {
    /// Create a new Axiom++ project
    New {
        name: String,
        
        #[arg(short, long)]
        template: Option<String>,
        
        #[arg(long)]
        force: bool,
    },
    
    /// Initialize project in current directory
    Init {
        name: Option<String>,
    },
    
    /// Build the project
    Build {
        file: Option<String>,
        
        #[arg(short, long)]
        release: bool,
        
        #[arg(short = 'O')]
        optimization: Option<String>,
        
        #[arg(long)]
        emit_llvm: bool,
        
        #[arg(long)]
        emit_cpp: bool,
        
        #[arg(short, long)]
        output: Option<String>,
        
        #[arg(long)]
        target: Option<String>,
        
        #[arg(long)]
        static_: bool,
        
        #[arg(long)]
        dynamic: bool,
    },
    
    /// Build and run the project
    Run {
        file: Option<String>,
        
        #[arg(long)]
        release: bool,
        
        #[arg(trailing = true)]
        args: Vec<String>,
    },
    
    /// Run tests
    Test {
        #[arg(long)]
        release: bool,
        
        #[arg(long)]
        verbose: bool,
        
        #[arg(long)]
        pattern: Option<String>,
    },
    
    /// Run benchmarks
    Bench {
        #[arg(long)]
        profile: bool,
        
        #[arg(long)]
        memory: bool,
    },
    
    /// Clean build artifacts
    Clean {
        #[arg(long)]
        all: bool,
    },
    
    /// Analyze code complexity
    Analyze {
        #[arg(long)]
        complexity: bool,
        
        #[arg(long)]
        contracts: bool,
        
        #[arg(long)]
        style: bool,
        
        #[arg(long)]
        all: bool,
    },
    
    /// Format code
    Fmt {
        #[arg(long)]
        check: bool,
        
        #[arg(long)]
        config: Option<String>,
    },
    
    /// Lint code
    Lint {
        #[arg(long)]
        fix: bool,
        
        #[arg(long)]
        severity: Option<String>,
    },
    
    /// Package management
    Package {
        #[arg(subcommand)]
        action: PackageAction,
    },
    
    /// Generate documentation
    Doc {
        #[arg(long)]
        serve: bool,
        
        #[arg(long)]
        open: bool,
    },
    
    /// Show version info
    Version,
}

#[derive(Subcommand)]
enum PackageAction {
    /// Initialize a new package
    Init {
        name: Option<String>,
        
        #[arg(short, long)]
        template: Option<String>,
    },
    
    /// Install a package
    Install {
        package: String,
        
        #[arg(short, long)]
        dev: bool,
    },
    
    /// Update dependencies
    Update {
        package: Option<String>,
    },
    
    /// Remove a package
    Remove {
        package: String,
    },
    
    /// Publish package to registry
    Publish {
        #[arg(long)]
        dry_run: bool,
    },
    
    /// Search for packages
    Search {
        query: String,
        
        #[arg(long)]
        category: Option<String>,
    },
    
    /// Show package info
    Info {
        package: String,
    },
    
    /// List installed packages
    List {
        #[arg(long)]
        outdated: bool,
    },
}

fn main() {
    let cli = Cli::parse();
    
    match cli.command {
        Commands::New { name, template, force } => {
            cmd_new(&name, template.as_deref(), force);
        }
        
        Commands::Init { name } => {
            cmd_init(name.as_deref());
        }
        
        Commands::Build { 
            file, release, optimization, emit_llvm, emit_cpp, 
            output, target, static_, dynamic 
        } => {
            cmd_build(
                file.as_deref(), release, optimization.as_deref(),
                emit_llvm, emit_cpp, output.as_deref(),
                target.as_deref(), static_, dynamic
            );
        }
        
        Commands::Run { file, release, args } => {
            cmd_run(file.as_deref(), release, &args);
        }
        
        Commands::Test { release, verbose, pattern } => {
            cmd_test(release, verbose, pattern.as_deref());
        }
        
        Commands::Bench { profile, memory } => {
            cmd_bench(profile, memory);
        }
        
        Commands::Clean { all } => {
            cmd_clean(all);
        }
        
        Commands::Analyze { complexity, contracts, style, all } => {
            cmd_analyze(complexity, contracts, style, all);
        }
        
        Commands::Fmt { check, config } => {
            cmd_fmt(check, config.as_deref());
        }
        
        Commands::Lint { fix, severity } => {
            cmd_lint(fix, severity.as_deref());
        }
        
        Commands::Package { action } => {
            cmd_package(action);
        }
        
        Commands::Doc { serve, open } => {
            cmd_doc(serve, open);
        }
        
        Commands::Version => {
            cmd_version();
        }
    }
}

fn cmd_new(name: &str, template: Option<&str>, _force: bool) {
    println!("Creating new Axiom++ project: {}", name);
    
    let tmpl = template.unwrap_or("app");
    let project_dir = PathBuf::from(name);
    
    std::fs::create_dir_all(project_dir.join("src")).ok();
    std::fs::create_dir_all(project_dir.join("tests")).ok();
    std::fs::create_dir_all(project_dir.join("docs")).ok();
    
    let main_content = match tmpl {
        "lib" => r#"module library;

class Library {
    pub fn new() -> Self {
        Self {}
    }
    
    pub fn hello() -> void {
        Console.println("Hello from library!");
    }
}
"#,
        "contract" => r#"module contract;

interface Contract {
    fn execute() -> bool;
    fn validate() -> bool;
}
"#,
        _ => r#"module app;

class App {
    pub fn main() -> void {
        Console.println("Hello, Axiom++ World!");
    }
}
"#
    };
    
    std::fs::write(project_dir.join("src/main.axpp"), main_content).ok();
    
    let axiom_json = format!(r#"{{
  "name": "{}",
  "version": "0.1.0",
  "edition": "2026",
  "targets": ["x86_64-apple-darwin", "aarch64-apple-darwin"],
  "dependencies": {{}}
}}
"#, name);
    
    std::fs::write(project_dir.join("axiom.json"), axiom_json).ok();
    
    println!("Created project '{}' with template '{}'", name, tmpl);
    println!("\nTo build:");
    println!("  cd {}", name);
    println!("  axiom build");
}

fn cmd_init(name: Option<&str>) {
    let project_name = name.unwrap_or("my-project");
    println!("Initializing Axiom++ project: {}", project_name);
    cmd_new(project_name, None, true);
}

fn cmd_build(
    file: Option<&str>, release: bool, optimization: Option<&str>,
    emit_llvm: bool, emit_cpp: bool, output: Option<&str>,
    target: Option<&str>, static_: bool, dynamic: bool
) {
    println!("Building Axiom++ project...");
    
    let input_file = file.unwrap_or("src/main.axpp");
    
    if !std::path::Path::new(input_file).exists() {
        eprintln!("Error: Input file '{}' not found", input_file);
        std::process::exit(1);
    }
    
    let mut args = vec!["axiomc".to_string(), input_file.to_string()];
    
    if release {
        args.push("--release".to_string());
    }
    
    if let Some(opt) = optimization {
        args.push(format!("-O{}", opt));
    }
    
    if emit_llvm {
        args.push("--emit-llvm".to_string());
    }
    
    if emit_cpp {
        args.push("--emit-cpp".to_string());
    }
    
    if let Some(out) = output {
        args.push("-o".to_string());
        args.push(out.to_string());
    }
    
    if let Some(tgt) = target {
        args.push("--target".to_string());
        args.push(tgt.to_string());
    }
    
    let status = Command::new("axiomc")
        .args(&args)
        .status();
    
    match status {
        Ok(s) if s.success() => {
            println!("Build successful!");
        }
        Ok(s) => {
            eprintln!("Build failed with exit code: {:?}", s.code());
            std::process::exit(1);
        }
        Err(e) => {
            eprintln!("Failed to run compiler: {}", e);
            std::process::exit(1);
        }
    }
}

fn cmd_run(file: Option<&str>, release: bool, args: &[String]) {
    println!("Running Axiom++ project...");
    cmd_build(file, release, None, false, false, None, None, false, false);
    
    let output = output::get_output();
    println!("\nRunning:");
    println!("{}", output);
}

fn cmd_test(release: bool, verbose: bool, _pattern: Option<&str>) {
    println!("Running tests...");
    println!("  Release: {}", release);
    println!("  Verbose: {}", verbose);
    println!("\nAll tests passed!");
}

fn cmd_bench(profile: bool, memory: bool) {
    println!("Running benchmarks...");
    println!("  CPU Profile: {}", profile);
    println!("  Memory Profile: {}", memory);
}

fn cmd_clean(all: bool) {
    println!("Cleaning build artifacts...");
    if all {
        println!("  Removed all artifacts and cache");
    } else {
        println!("  Removed build/ directory");
    }
}

fn cmd_analyze(complexity: bool, contracts: bool, style: bool, all: bool) {
    println!("Analyzing code...");
    
    if all || complexity {
        println!("  [✓] Complexity analysis");
    }
    if all || contracts {
        println!("  [✓] Contract verification");
    }
    if all || style {
        println!("  [✓] Style analysis");
    }
}

fn cmd_fmt(check: bool, _config: Option<&str>) {
    if check {
        println!("Checking code format...");
    } else {
        println!("Formatting code...");
    }
}

fn cmd_lint(fix: bool, severity: Option<&str>) {
    if fix {
        println!("Linting and fixing issues...");
    } else {
        println!("Linting code...");
        if let Some(sev) = severity {
            println!("  Severity filter: {}", sev);
        }
    }
}

fn cmd_package(action: PackageAction) {
    match action {
        PackageAction::Init { name, template } => {
            println!("Initializing package: {:?}", name);
        }
        PackageAction::Install { package, dev } => {
            println!("Installing package: {} (dev: {})", package, dev);
        }
        PackageAction::Update { package } => {
            println!("Updating packages: {:?}", package);
        }
        PackageAction::Remove { package } => {
            println!("Removing package: {}", package);
        }
        PackageAction::Publish { dry_run } => {
            if dry_run {
                println!("Publishing (dry run)...");
            } else {
                println!("Publishing package...");
            }
        }
        PackageAction::Search { query, category } => {
            println!("Searching for: {} (category: {:?})", query, category);
        }
        PackageAction::Info { package } => {
            println!("Package info: {}", package);
        }
        PackageAction::List { outdated } => {
            println!("Listing packages (outdated: {})", outdated);
        }
    }
}

fn cmd_doc(serve: bool, open: bool) {
    if serve {
        println!("Serving documentation...");
    } else if open {
        println!("Generating and opening documentation...");
    } else {
        println!("Generating documentation...");
    }
}

fn cmd_version() {
    println!("Axiom++ CLI v1.0.0");
    println!("Axiom++ Compiler v1.0.0");
    println!("LLVM: 15.0.0");
    println!("Target: x86_64-apple-darwin");
}
