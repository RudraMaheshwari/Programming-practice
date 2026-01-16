import os
import pypdf
import PyPDF2
from typing import Union, IO, List, Dict
from io import BytesIO
from src.schema.state import PDFContent
from src.utils.pdf_operations import PDFTextProcessor

try:
    PYPDF_AVAILABLE = True
except ImportError:
    PYPDF_AVAILABLE = False

class PDFProcessor:
    """Tool for processing PDF files and extracting text content."""

    MAX_CHAR_LIMIT = 10000

    def __init__(self):
        pass

    def extract_text_from_pdf(self, pdf_file: Union[BytesIO, IO]) -> PDFContent:
        try:
            pdf_file.seek(0)
            pdf_reader = PyPDF2.PdfReader(pdf_file)
            page_count = len(pdf_reader.pages)

            extracted_text = ""
            for page in pdf_reader.pages:
                try:
                    text = page.extract_text()
                    if text:
                        extracted_text += text + "\n"
                except Exception as page_error:
                    print(f"[WARNING] Failed to extract text from page: {page_error}")
                    continue

            if extracted_text.strip():
                cleaned_text = PDFTextProcessor.clean_text(extracted_text)
                return self._build_pdf_content(cleaned_text, page_count)
            else:
                return PDFContent(
                    text="",
                    page_count=page_count,
                    word_count=0,
                    extracted_successfully=False,
                    error_message="No text extracted from PDF"
                )

        except Exception as e:
            print(f"[WARNING] PyPDF2 failed: {e}")
            
            if PYPDF_AVAILABLE:
                try:
                    pdf_file.seek(0)
                    pdf_reader = pypdf.PdfReader(pdf_file)
                    page_count = len(pdf_reader.pages)

                    extracted_text = ""
                    for page in pdf_reader.pages:
                        try:
                            text = page.extract_text()
                            if text:
                                extracted_text += text + "\n"
                        except Exception as page_error:
                            print(f"[WARNING] Failed to extract text from page: {page_error}")
                            continue

                    if extracted_text.strip():
                        cleaned_text = PDFTextProcessor.clean_text(extracted_text)
                        return self._build_pdf_content(cleaned_text, page_count)
                    else:
                        return PDFContent(
                            text="",
                            page_count=page_count,
                            word_count=0,
                            extracted_successfully=False,
                            error_message="No text extracted from PDF"
                        )

                except Exception as pypdf_error:
                    print(f"[ERROR] Both PyPDF2 and pypdf failed: {pypdf_error}")
                    return PDFContent(
                        text="",
                        page_count=0,
                        word_count=0,
                        extracted_successfully=False,
                        error_message=f"PyPDF2 error: {e}, pypdf error: {pypdf_error}"
                    )
            else:
                return PDFContent(
                    text="",
                    page_count=0,
                    word_count=0,
                    extracted_successfully=False,
                    error_message=str(e)
                )

    def extract_texts_from_local_files(self, pdf_directory: str) -> List[Dict]:
        """Extract text from PDF files in a local directory"""
        pdf_documents = []
        
        if not os.path.exists(pdf_directory):
            print(f"[ERROR] Directory {pdf_directory} does not exist")
            return pdf_documents

        for file_name in os.listdir(pdf_directory):
            if file_name.lower().endswith('.pdf'):
                try:
                    file_path = os.path.join(pdf_directory, file_name)
                    with open(file_path, 'rb') as pdf_file:
                        pdf_bytes = BytesIO(pdf_file.read())
                        pdf_content = self.extract_text_from_pdf(pdf_bytes)
                        
                        print(f"[DEBUG] PDF content type: {type(pdf_content)}")
                        print(f"[DEBUG] PDF content attributes: {dir(pdf_content)}")
                        
                        if hasattr(pdf_content, 'extracted_successfully') and pdf_content.extracted_successfully and pdf_content.text:
                            pdf_documents.append({
                                "id": file_name.replace(".pdf", ""),
                                "text": pdf_content.text,
                                "metadata": {"file_name": file_name}
                            })
                            print(f"[INFO] Successfully processed: {file_name}")
                        else:
                            print(f"[WARNING] Failed to extract text from: {file_name}")
                            if hasattr(pdf_content, 'error_message'):
                                print(f"[WARNING] Error message: {pdf_content.error_message}")
                            
                except Exception as e:
                    print(f"[ERROR] Failed to process file '{file_name}': {e}")

        return pdf_documents

    def _build_pdf_content(self, cleaned_text: str, page_count: int) -> PDFContent:
        truncated_text = cleaned_text[:self.MAX_CHAR_LIMIT]
        return PDFContent(
            text=truncated_text,
            page_count=page_count,
            word_count=len(truncated_text.split()),
            extracted_successfully=True
        )
