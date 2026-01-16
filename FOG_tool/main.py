import os
from dotenv import load_dotenv
from rich.console import Console
from rich.panel import Panel
from rich.rule import Rule
from rich.prompt import Prompt
from rich.table import Table
from rich.status import Status
from src.orchestration.swarm_orchestrator import create_orchestrator
from src.utils.database import DatabaseManager

def display_welcome_banner(console: Console):
    """Display welcome banner with system information."""
    console.print(Rule("COMPANY KNOWLEDGE & COACHING SYSTEM", style="bold blue"))
    console.print()
    console.print("This system provides:")
    console.print("📚 [cyan]Knowledge Collection[/cyan] - Gather and validate company information")
    console.print("🤖 [green]AI Coach[/green] - Interactive business coaching with FOG analysis")
    console.print("🔍 [yellow]Vector Store[/yellow] - Dual collection validation system")
    console.print("💾 [magenta]Database Storage[/magenta] - Persistent data management")
    console.print("⚡ [red]LangGraph Swarm[/red] - Intelligent agent orchestration")
    console.print()

def display_system_status(console: Console, orchestrator, show_details: bool = False):
    """Display current system status."""
    status = orchestrator.get_system_status()
    
    table = Table(title="System Status", show_header=True, header_style="bold magenta")
    table.add_column("Component", style="cyan", width=20)
    table.add_column("Status", style="green", width=30)
    table.add_column("Details", style="yellow")
    
    table.add_row("LangGraph Workflow", status.get("workflow_status", "Unknown"), "Swarm orchestration active")
    table.add_row("Company Data", f"{status['vector_store']['company_documents']} chunks", "PDF documents processed")
    table.add_row("User Data", f"{status['vector_store']['user_documents']} entries", "Validated answers stored")
    table.add_row("Checkpointer", status.get("checkpointer", "Unknown"), "Memory management")
    
    console.print(table)
    console.print()

def main():
    load_dotenv()
    api_key = os.getenv('GEMINI_API_KEY')
    
    if not api_key:
        print("GEMINI_API_KEY not found in environment variables")
        return

    console = Console()
    display_welcome_banner(console)
    
    with Status("Initializing LangGraph swarm system...", console=console) as status:
        orchestrator = create_orchestrator(api_key)
        
        status.update("Processing company PDFs...")
        init_result = orchestrator.initialize_system("src/data/company_pdf's")
        
    console.print(Panel(init_result, title="Initialization", border_style="green" if "initialized" in init_result.lower() else "yellow"))
    console.print()
    
    display_system_status(console, orchestrator)
    
    console.print(Rule("INTERACTIVE SESSION"))
    console.print("Commands: 'status' (system info), 'reset' (restart session), 'quit' (exit)")
    console.print()
    
    console.print("Starting knowledge collection process...")
    initial_response = orchestrator.process_message("Hello, I'm ready to start collecting knowledge.")
    console.print(Panel(
        initial_response["message"], 
        title=f"{initial_response['agent']}", 
        border_style="blue"
    ))
    
    while True:
        try:
            user_input = Prompt.ask("You").strip()
            
            if not user_input:
                console.print("Please enter a message or command.", style="yellow")
                continue
            
            if user_input.lower() == "status":
                display_system_status(console, orchestrator, show_details=True)
                continue
                
            elif user_input.lower() == "reset":
                reset_result = orchestrator.reset_session()
                console.print(Panel(reset_result, title="System Reset", border_style="cyan"))
                
                initial_response = orchestrator.process_message("Hello, I'm ready to start collecting knowledge.")
                console.print(Panel(
                    initial_response["message"], 
                    title=f"{initial_response['agent']}", 
                    border_style="blue"
                ))
                continue
                
            elif user_input.lower() in ['quit', 'exit', 'stop']:
                console.print("Thank you for using the Knowledge & Coaching System!", style="cyan")
                break
            
            response = orchestrator.process_message(user_input)
            
            if response["status"] == "terminated":
                console.print(Panel(response["message"], title="Session", border_style="red"))
                break
                
            elif response["status"] == "error":
                console.print(Panel(response["message"], title="Error", border_style="red"))
                
            elif response["status"] == "handoff_complete":
                console.print(Panel(
                    response["message"], 
                    title="Agent Handoff", 
                    border_style="magenta"
                ))
                
            else:
                if "KnowledgeCollector" in response["agent"]:
                    border_style = "blue"
                elif "ConversationalCoach" in response["agent"]:
                    border_style = "green"
                else:
                    border_style = "cyan"
                    
                console.print(Panel(
                    response["message"], 
                    title=response["agent"], 
                    border_style=border_style
                ))
                    
        except KeyboardInterrupt:
            console.print("\n[yellow]Session interrupted by user. Goodbye![/yellow]")
            break
            
        except Exception as e:
            console.print(f"[red]Unexpected error: {str(e)}[/red]")
            console.print("[yellow]Please try again or type 'reset' to restart the session.[/yellow]")

    console.print()
    console.print(Rule("SESSION SUMMARY"))
    
    try:
        final_status = orchestrator.get_system_status()
        
        db_manager = DatabaseManager()
        companies = db_manager.list_companies()
        
        if companies:
            console.print(f"Database contains {len(companies)} company records")
            
            recent_table = Table(title="Recent Companies", show_header=True)
            recent_table.add_column("Company Name", style="cyan")
            recent_table.add_column("Created", style="green")
            recent_table.add_column("ID", style="dim")
            
            for company in companies[-5:]: 
                recent_table.add_row(
                    str(company['company_name']), 
                    str(company['created_at']), 
                    str(company['id'])
                )
            console.print(recent_table)
        
        vs_stats = final_status["vector_store"]
        console.print(f"Vector Store: {vs_stats['company_documents']} company docs, {vs_stats['user_documents']} user entries")
            
    except Exception as e:
        console.print(f"[red]Error generating summary: {str(e)}[/red]")

if __name__ == "__main__":
    main()
    