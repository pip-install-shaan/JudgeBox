import { useEffect, useState } from "react";
import { Link, useParams } from "react-router-dom";
import { ArrowLeft, Code2, Send } from "lucide-react";
import api from "../services/api";

const starterCode = `#include <iostream>
using namespace std;

int main() {
    // Write your solution here

    return 0;
}`;

function getSubmissionError(err) {
  const status = err.response?.status;

  if (!err.response) {
    return "Unable to connect to JudgeBox. Please check that the backend server is running.";
  }

  switch (status) {
    case 400:
      return "Invalid submission. Please check your code and submission details.";

    case 401:
      return "Your session has expired or you are not logged in. Please log in again.";

    case 403:
      return "You are not authorized to perform this action.";

    case 404:
      return "The selected problem could not be found.";

    case 409:
      return (
        err.response.data?.detail ||
        "This problem is not ready for submissions because test cases are not configured."
      );

    case 413:
      return "Your submitted code is too large. Please reduce its size and try again.";

    case 422:
      return (
        err.response.data?.detail ||
        "Invalid submission data. Please check your submission."
      );

    default:
      if (status >= 500) {
        return "The server encountered an error. Please try again later.";
      }

      return (
        err.response.data?.detail ||
        "Submission failed. Please try again."
      );
  }
}

function getVerdictClass(verdict) {
  switch (verdict) {
    case "Accepted":
      return "verdict-accepted";

    case "Wrong Answer":
      return "verdict-wrong-answer";

    case "Compilation Error":
      return "verdict-compilation-error";

    case "Runtime Error":
      return "verdict-runtime-error";

    case "Time Limit Exceeded":
      return "verdict-time-limit";

    default:
      return "verdict-unknown";
  }
}

function SolveProblem() {
  const { problemId } = useParams();

  const [problem, setProblem] = useState(null);
  const [sourceCode, setSourceCode] = useState(starterCode);
  const [loading, setLoading] = useState(true);
  const [submitting, setSubmitting] = useState(false);
  const [error, setError] = useState("");
  const [result, setResult] = useState(null);

  useEffect(() => {
    let active = true;

    api
      .get(`/problems/${problemId}`)
      .then((response) => {
        if (active) {
          setProblem(response.data);
          setError("");
        }
      })
      .catch((err) => {
        if (active) {
          setError(
            err.response?.data?.detail ||
              "Unable to load problem details. Please try again."
          );
        }
      })
      .finally(() => {
        if (active) {
          setLoading(false);
        }
      });

    return () => {
      active = false;
    };
  }, [problemId]);

  const handleSubmit = async (event) => {
    event.preventDefault();

    if (submitting) {
      return;
    }

    if (!sourceCode.trim()) {
      setError("Please enter your C++ code before submitting.");
      return;
    }

    try {
      setSubmitting(true);
      setError("");
      setResult(null);

      const response = await api.post("/submissions", {
        problem_id: Number(problemId),
        language: "cpp",
        source_code: sourceCode,
      });

      setResult(response.data);
    } catch (err) {
      setError(getSubmissionError(err));
    } finally {
      setSubmitting(false);
    }
  };

  if (loading) {
    return (
      <div className="platform-page">
        <div className="platform-container">
          <p className="empty-state">Loading problem...</p>
        </div>
      </div>
    );
  }

  if (!problem) {
    return (
      <div className="platform-page">
        <div className="platform-container">
          <p className="create-form-error" role="alert">
            {error}
          </p>

          <Link to="/problems" className="problem-back">
            <ArrowLeft size={18} />
            Back to Problems
          </Link>
        </div>
      </div>
    );
  }

  return (
    <div className="platform-page solve-page">
      <div className="platform-container">
        <Link to={`/problems/${problemId}`} className="problem-back">
          <ArrowLeft size={18} />
          Back to Problem
        </Link>

        <div className="page-heading">
          <div>
            <span className="eyebrow">CODE SUBMISSION</span>
            <h1>{problem.title}</h1>

            <span
              className={`difficulty ${problem.difficulty.toLowerCase()}`}
            >
              {problem.difficulty}
            </span>
          </div>

          <Code2 size={42} className="heading-icon" />
        </div>

        <section className="solve-problem-description">
          <h2>Problem Description</h2>
          <p>{problem.description}</p>
        </section>

        <form className="code-editor-form" onSubmit={handleSubmit}>
          <div className="code-editor-heading">
            <h2>C++ Code Editor</h2>
            <span>Language: C++</span>
          </div>

          <textarea
            className="code-editor-input"
            value={sourceCode}
            onChange={(event) => setSourceCode(event.target.value)}
            spellCheck="false"
            autoCapitalize="off"
            autoComplete="off"
            aria-label="C++ source code"
          />

          {error && (
            <p className="create-form-error" role="alert">
              {error}
            </p>
          )}

          <div className="create-form-actions">
            <button
              type="submit"
              disabled={submitting || !sourceCode.trim()}
            >
              <Send size={16} />
              {submitting ? "Submitting..." : "Submit Solution"}
            </button>
          </div>
        </form>

        {result && (
          <section className="submission-result" aria-live="polite">
            <h2>Submission Result</h2>

            <p>
              <strong>Submission ID:</strong> {result.id}
            </p>

            <p>
              <strong>Verdict:</strong>{" "}
              <span className={getVerdictClass(result.verdict)}>
                {result.verdict}
              </span>
            </p>

            <p>
              <strong>Execution Time:</strong>{" "}
              {result.execution_time_ms ?? "N/A"} ms
            </p>

            <div>
              <h3>Program Output</h3>
              <pre>
                {result.stdout || "No standard output."}
              </pre>
            </div>

            <div>
              <h3>Error Output</h3>
              <pre>
                {result.stderr || "No error output."}
              </pre>
            </div>
          </section>
        )}
      </div>
    </div>
  );
}

export default SolveProblem;
