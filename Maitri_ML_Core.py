import nltk
from nltk.sentiment import SentimentIntensityAnalyzer

# Initialize the analyzer (Space-grade sentiment analysis!)
nltk.download('vader_lexicon', quiet=True)
sia = SentimentIntensityAnalyzer()

def calculate_severity(text):
    scores = sia.polarity_scores(text)
    compound = scores['compound'] # Ranges from -1 (negative) to 1 (positive)
    
    # Logic: Lower sentiment = Higher Severity
    # We map -1.0 to severity 10, and 1.0 to severity 1
    severity = int((1 - compound) * 4.5) + 1
    return max(1, min(10, severity))

# Test Cases for the Astronaut logs
logs = [
    "System check complete. Feeling great and ready for the spacewalk.",
    "I'm feeling a bit tired today, but the view is still amazing.",
    "The isolation is getting hard. I'm not sleeping well and I'm very anxious."
]

print("--- MAITRI ML Sentiment Analysis ---")
for log in logs:
    sev = calculate_severity(log)
    print(f"Log: \"{log}\"")
    print(f"Calculated Severity: {sev}/10\n")