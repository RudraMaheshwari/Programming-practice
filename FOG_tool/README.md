# Company Knowledge Collector with Reranker

A sophisticated tool for collecting and analyzing company knowledge using AI-powered reranking for improved search quality and speed.

## Features

- **Reranker Integration**: Uses Flash Reranker to improve search result quality
- **Vector Store Persistence**: Automatically persists and loads vector store data
- **FOG Extraction**: Extracts Facts, Opinions, and Gossips from company data
- **Optimized Codebase**: Removed redundancy and improved performance
- **PDF Processing**: Automatic text extraction and chunking from PDF documents

## Setup

1. Install dependencies:
```bash
pip install -r requirements.txt
```

2. Set up environment variables:
```bash
# Required
GEMINI_API_KEY=your_gemini_api_key_here

# Optional (for reranker functionality)
# Flash Reranker is used automatically, no API key needed

# Optional (for debugging)
FOG_DEBUG_MAX_CHARS=4000
```

3. Add PDF documents to `src/data/company_pdf's/` directory

4. Run the application:
```bash
python main.py
```

## Reranker Functionality

The system now includes a two-stage retrieval process:

1. **Initial Retrieval**: FAISS vector similarity search retrieves initial candidates
2. **Reranking**: Flash Reranker refines results for better relevance

### Benefits:
- Improved search quality and relevance
- Better handling of semantic similarity
- Reduced noise in search results
- Faster processing with optimized retrieval

## Code Optimizations

### Vector Store (`src/services/vector_store.py`)
- Added reranker integration with Flash Reranker
- Improved persistence handling
- Optimized query processing with two-stage retrieval
- Added `is_persisted()` method for better state management

### Knowledge Collector (`src/agent/knowledge_collector.py`)
- Removed redundant code and comments
- Improved state initialization
- Vector store integration
- Better error handling for missing vector store

### Main Application (`main.py`)
- Extracted functions for better modularity
- Improved vector store initialization
- Better error handling and user feedback
- Cleaner code structure

## Usage

1. **Start the application**: The system automatically initializes the vector store
2. **Provide company name**: Enter your company name when prompted
3. **Answer categories**: Respond to knowledge collection questions
4. **Extract FOG**: Use option 4 to extract Facts, Opinions, and Gossips
5. **Save data**: Use option 2 to save collected information to database

## File Structure

```
src/
├── agent/
│   └── knowledge_collector.py    # Main agent with reranker integration
├── services/
│   └── vector_store.py          # Vector store with reranker
├── tools/
│   ├── knowledge_tools.py       # Knowledge collection tools
│   └── pdf_processor.py         # PDF processing utilities
├── utils/
│   ├── database.py              # Database operations
│   ├── knowledge_extractor.py   # Knowledge extraction utilities
│   └── pdf_operations.py        # PDF text processing
├── prompts/
│   ├── FOG_extraction_prompt.py # FOG extraction prompts
│   └── system_prompts.py        # System prompts
└── schema/
    └── state.py                 # State management
```

## Performance Improvements

- **Persistence**: Vector store automatically persists and loads existing data
- **Reranking**: Improved search quality with Flash Reranker
- **Optimization**: Removed redundant code and improved efficiency
- **Modularity**: Better code organization and reusability

## Requirements

- Python 3.8+
- Gemini API key (required)
- Flash Reranker (automatic, no API key needed)
- PDF documents for processing

## Notes

- The reranker is optional but recommended for better results
- Vector store automatically handles persistence
- System gracefully handles missing PDFs or API keys
- All code has been optimized to remove redundancy
