
import { useEffect, useState } from "react";
import { Link, useParams } from "react-router-dom";
import {
  ArrowLeft,
  CheckCircle2,
  Clock,
  XCircle,
  FileCode2,
  AlertCircle,
  Terminal,
} from "lucide-react";

import api from "../services/api";

function getVerdictClass(verdict) {
  switch (verdict) {
    case "Accepted":
      return "accepted";
    case "Wrong Answer":
      return "wrong-answer";
    case "Compilation Error":
      return "compilation-error";
    case "Runtime Error":
      return "runtime-error";
    case "Time Limit Exceeded":
      return "time-limit-exceeded";
    default:
      return "pending";
  }
}

function getVerdictIcon(verdict) {
  switch (verdict) {
    case "Accepted":
      return <CheckCircle2 size={20} />;
    case "Wrong Answer":
    case "Compilation Error":
    case "Runtime Error":
      return <XCircle size={20} />;
    default:
      return <Clock size={20} />;
  }
}

function SubmissionDetails() {
  const { submissionId } = useParams();

  const [submission, setSubmission] = useState(null);
  const [problemTitle, setProblemTitle] = useState("");
  const [loading, setLoading] = useState(true);
  const [error, setError] = useState("");
  const [unauthorized, setUnauthorized] = useState(false);

  useEffect(() => {
    let active = true;

    const fetchSubmission = async () => {
      try {
        setLoading(true);
        setError("");
        setUnauthorized(false);

        const token = localStorage.getItem("access_token");

        if (!token) {
          setUnauthorized(true);
          setError("Please log in to view submission details.");
          return;
        }

        // Fetch individual submission.
        const response = await api.get(
          `/submissions/${submissionId}`
        );

        if (!active) return;

        setSubmission(response.data);

        // Fetch the associated problem title.
        try {
          const problemResponse = await api.get(
            `/problems/${response.data.problem_id}`
          );

          if (active) {
            setProblemTitle(problemResponse.data.title);
          }
        } catch {
          if (active) {
            setProblemTitle(
              `Problem #${response.data.problem_id}`
            );
          }
        }
      } catch (err) {
        if (!active) return;

        if (err.response?.status === 401) {
          setUnauthorized(true);
          setError("Your session has expired. Please log in again.");
        } else if (err.response?.status === 403) {
          setError("You cannot access another user's submission.");
        } else if (err.response?.status === 404) {
          setError("Submission not found.");
        } else {
          setError(
            err.response?.data?.detail ||
              "Unable to load submission details."
          );
        }
      } finally {
        if (active) {
          setLoading(false);
        }
      }
    };

    fetchSubmission();

    return () => {
      active = false;
    };
  }, [submissionId]);

  return (
    <div className="platform-page">
      <div className="platform-container">

        <Link to="/submissions" className="submission-back-link">
          <ArrowLeft size={18} />
          Back to Submissions
        </Link>

        <div className="page-heading">
          <div>
            <span className="eyebrow">SUBMISSION DETAILS</span>
            <h1>Submission #{submissionId}</h1>
            <p>View your submission and judging results.</p>
          </div>

          <FileCode2 size={42} className="heading-icon" />
        </div>

        {loading ? (
          <div className="submission-message">
            <Clock size={22} />
            <p>Loading submission details...</p>
          </div>
        ) : error ? (
          <div className="submission-message">
            <AlertCircle size={22} />
            <p>{error}</p>

            {unauthorized && (
              <Link to="/login" className="primary-button">
                Login Again
              </Link>
            )}
          </div>
        ) : submission ? (
          <>
            <div className="submission-detail-card">
              <h2>Judging Result</h2>

              <div
                className={`submission-status ${getVerdictClass(
                  submission.verdict
                )}`}
              >
                {getVerdictIcon(submission.verdict)}
                {submission.verdict || "Pending"}
              </div>

              <div className="submission-detail-grid">
                <div>
                  <span>Problem</span>
                  <strong>
                    {problemTitle ||
                      `Problem #${submission.problem_id}`}
                  </strong>
                </div>

                <div>
                  <span>Language</span>
                  <strong>
                    {submission.language?.toUpperCase() || "-"}
                  </strong>
                </div>

                <div>
                  <span>Submission ID</span>
                  <strong>{submission.id}</strong>
                </div>

                <div>
                  <span>User ID</span>
                  <strong>{submission.user_id}</strong>
                </div>

                <div>
                  <span>Execution Time</span>
                  <strong>
                    {submission.execution_time_ms != null
                      ? `${submission.execution_time_ms} ms`
                      : "-"}
                  </strong>
                </div>

                <div>
                  <span>Submitted At</span>
                  <strong>
                    {submission.created_at
                      ? new Date(
                          submission.created_at
                        ).toLocaleString()
                      : "-"}
                  </strong>
                </div>
              </div>
            </div>

            <div className="submission-output-card">
              <h2>
                <Terminal size={20} />
                Standard Output
              </h2>

              <pre>
                {submission.stdout ||
                  "No standard output available."}
              </pre>
            </div>

            <div className="submission-output-card">
              <h2>
                <AlertCircle size={20} />
                Standard Error
              </h2>

              <pre>
                {submission.stderr || "No standard errors."}
              </pre>
            </div>
          </>
        ) : null}
      </div>
    </div>
  );
}

export default SubmissionDetails;
