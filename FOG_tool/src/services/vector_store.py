import os
from typing import List, Dict, Optional
from langchain_community.vectorstores import FAISS
from langchain_huggingface import HuggingFaceEmbeddings
from langchain_core.documents import Document
from src.utils.pdf_operations import PDFTextProcessor

class PDFVectorStore:
    def __init__(self, persist_directory: str = "src/data/vector_store"):
        self.persist_directory = persist_directory
        self.embedding_fn = HuggingFaceEmbeddings(model_name="sentence-transformers/all-MiniLM-L6-v2")
        
        self.company_data_path = os.path.join(persist_directory, "company_data")
        self.user_answered_data_path = os.path.join(persist_directory, "user_answered_data")
        
        if os.path.exists(self.company_data_path):
            self.company_data_store = FAISS.load_local(
                self.company_data_path, 
                self.embedding_fn, 
                allow_dangerous_deserialization=True
            )
        else:
            self.company_data_store = None
            
        if os.path.exists(self.user_answered_data_path):
            self.user_answered_data_store = FAISS.load_local(
                self.user_answered_data_path, 
                self.embedding_fn, 
                allow_dangerous_deserialization=True
            )
        else:
            self.user_answered_data_store = None

    def embed_company_documents(self, docs: List[Dict]):
        """Add PDF documents to the company_data collection."""
        all_chunks = []
        for doc in docs:
            chunks = PDFTextProcessor.split_text(doc["text"])
            metadata = {
                "file_name": doc["metadata"]["file_name"],
                "collection": "company_data",
                "source": "pdf"
            }
            for i, chunk in enumerate(chunks):
                all_chunks.append(Document(
                    page_content=chunk,
                    metadata={**metadata, "chunk_id": f"{doc['id']}_{i}"}
                ))

        if self.company_data_store:
            self.company_data_store.add_documents(all_chunks)
        else:
            self.company_data_store = FAISS.from_documents(all_chunks, self.embedding_fn)

        os.makedirs(self.persist_directory, exist_ok=True)
        self.company_data_store.save_local(self.company_data_path)
        print(f"[INFO] Company Data Store: {len(all_chunks)} chunks across {len(docs)} document(s)")

    def embed_user_answers(self, category: str, answer: str, company_name: str):
        """Add validated user answers to the user_answered_data collection."""
        metadata = {
            "category": category,
            "company_name": company_name,
            "collection": "user_answered_data",
            "source": "user_input"
        }
        
        document = Document(
            page_content=f"Category: {category}\nAnswer: {answer}",
            metadata=metadata
        )

        if self.user_answered_data_store:
            self.user_answered_data_store.add_documents([document])
        else:
            self.user_answered_data_store = FAISS.from_documents([document], self.embedding_fn)

        os.makedirs(self.persist_directory, exist_ok=True)
        self.user_answered_data_store.save_local(self.user_answered_data_path)
        print(f"[INFO] User Answer Stored: {category} for {company_name}")

    def query_company_data(self, query_text: str, n_results: int = 10):
        """Query the company_data collection."""
        if not self.company_data_store:
            return {"documents": []}

        results = self.company_data_store.similarity_search_with_score(query_text, k=n_results)
        documents = [{"content": doc.page_content, "metadata": doc.metadata, "score": score} 
                    for doc, score in results] if results else []
        return {"documents": documents}

    def query_user_data(self, query_text: str, n_results: int = 10):
        """Query the user_answered_data collection."""
        if not self.user_answered_data_store:
            return {"documents": []}

        results = self.user_answered_data_store.similarity_search_with_score(query_text, k=n_results)
        documents = [{"content": doc.page_content, "metadata": doc.metadata, "score": score} 
                    for doc, score in results] if results else []
        return {"documents": documents}

    def get_all_company_documents(self):
        """Retrieve all documents from company_data collection."""
        if not self.company_data_store:
            return []
        
        all_documents = []
        for doc_id in self.company_data_store.index_to_docstore_id.values():
            doc = self.company_data_store.docstore._dict.get(doc_id)
            if doc:
                all_documents.append({
                    "content": doc.page_content,
                    "metadata": doc.metadata
                })
        
        return all_documents

    def get_all_user_documents(self):
        """Retrieve all documents from user_answered_data collection."""
        if not self.user_answered_data_store:
            return []
        
        all_documents = []
        for doc_id in self.user_answered_data_store.index_to_docstore_id.values():
            doc = self.user_answered_data_store.docstore._dict.get(doc_id)
            if doc:
                all_documents.append({
                    "content": doc.page_content,
                    "metadata": doc.metadata
                })
        
        return all_documents

    def count_company_docs(self):
        return len(self.company_data_store.index_to_docstore_id) if self.company_data_store else 0

    def count_user_docs(self):
        return len(self.user_answered_data_store.index_to_docstore_id) if self.user_answered_data_store else 0

    def validate_answer_against_company_data(self, category: str, user_answer: str, company_name: str = ""):
        """Validate user answer against company data and return consistency score."""
        if not self.company_data_store:
            return {"is_consistent": True, "confidence": 0.5, "reason": "No company data to validate against"}

        query = f"{category} {user_answer} {company_name}"
        company_results = self.query_company_data(query, n_results=5)
        
        if not company_results["documents"]:
            return {"is_consistent": True, "confidence": 0.3, "reason": "No relevant company data found"}

        highest_score = max([doc["score"] for doc in company_results["documents"]])
        
        if highest_score > 0.8:
            return {"is_consistent": True, "confidence": 0.9, "reason": "High similarity with existing company data"}
        elif highest_score > 0.6:  
            return {"is_consistent": True, "confidence": 0.7, "reason": "Moderate similarity with existing company data"}
        else:
            return {"is_consistent": False, "confidence": 0.4, "reason": "Low similarity - potential contradiction with company data"}