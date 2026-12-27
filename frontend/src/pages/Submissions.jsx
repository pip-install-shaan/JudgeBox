
import { useEffect, useState } from "react";
import { Link, useNavigate } from "react-router-dom";
import {
  CheckCircle2,
  Clock,
  XCircle,
  FileCode2,
  AlertCircle,
  Eye,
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
      return <CheckCircle2 size={16} />;
    case "Wrong Answer":
    case "Compilation Error":
    case "Runtime Error":
      return <XCircle size={16} />;
    default:
      return <Clock size={16} />;
  }
}

function formatDate(date) {
  if (!date) return "-";
  return new Date(date).toLocaleString();
}

function Submissions() {
  const navigate = useNavigate();

  const [submissions, setSubmissions] = useState([]);
  const [loading, setLoading] = useState(true);
  const [error, setError] = useState("");
  const [unauthorized, setUnauthorized] = useState(false);

  useEffect(() => {
    let active = true;

    const fetchSubmissions = async () => {
      try {
        setLoading(true);
        setError("");
        setUnauthorized(false);

        const token = localStorage.getItem("access_token");

        if (!token) {
          navigate("/login");
          return;
        }

        // Get authenticated user's ID.
        const userResponse = await api.get("/users/me");
        const userId = userResponse.data.id;

        // Get the user's submission history.
        const historyResponse = await api.get(
          `/submissions/user/${userId}/history`
        );

        // Get problem names.
        const problemsResponse = await api.get("/problems");

        const problemMap = {};

        problemsResponse.data.forEach((problem) => {
          problemMap[problem.id] = problem.title;
        });

        const formattedSubmissions = historyResponse.data.map(
          (submission) => ({
            ...submission,
            problem:
              problemMap[submission.problem_id] ||
              `Problem #${submission.problem_id}`,
          })
        );

        if (active) {
          setSubmissions(formattedSubmissions);
        }
      } catch (err) {
        if (!active) return;

        if (err.response?.status === 401) {
          setUnauthorized(true);
          setError("Your session has expired. Please log in again.");
        } else if (err.response?.status === 403) {
          setError("You are not authorized to view this history.");
        } else {
          setError(
            err.response?.data?.detail ||
              "Unable to load submission history. Please try again."
          );
        }
      } finally {
        if (active) {
          setLoading(false);
        }
      }
    };

    fetchSubmissions();

    return () => {
      active = false;
    };
  }, [navigate]);

  const acceptedCount = submissions.filter(
    (submission) => submission.verdict === "Accepted"
  ).length;

  const pendingCount = submissions.filter(
    (submission) => !submission.verdict
  ).length;

  return (
    <div className="platform-page">
      <div className="platform-container">

        <div className="page-heading">
          <div>
            <span className="eyebrow">YOUR CODING ACTIVITY</span>
            <h1>My Submissions</h1>
            <p>
              Review your previous code submissions and judging results.
            </p>
          </div>

          <FileCode2 size={42} className="heading-icon" />
        </div>

        {loading ? (
          <div className="submission-message">
            <Clock size={22} />
            <p>Loading your submission history...</p>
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
        ) : (
          <>
            <div className="submission-summary">
              <div>
                <span>Total Submissions</span>
                <h2>{submissions.length}</h2>
              </div>

              <div>
                <span>Accepted</span>
                <h2>{acceptedCount}</h2>
              </div>

              <div>
                <span>Pending</span>
                <h2>{pendingCount}</h2>
              </div>
            </div>

            {submissions.length === 0 ? (
              <div className="submission-message">
                <FileCode2 size={30} />
                <h2>No submissions yet</h2>
                <p>
                  You haven't submitted any solutions yet.
                  Visit the problems page and submit your first solution.
                </p>

                <Link to="/problems" className="primary-button">
                  Explore Problems
                </Link>
              </div>
            ) : (
              <div className="problem-table">
                <div className="submission-row submission-header">
                  <span>Problem</span>
                  <span>Language</span>
                  <span>Status</span>
                  <span>Runtime</span>
                  <span>Date</span>
                  <span>Details</span>
                </div>

                {submissions.map((submission) => (
                  <div
                    className="submission-row"
                    key={submission.id}
                  >
                    <strong>{submission.problem}</strong>

                    <span>
                      {submission.language?.toUpperCase() || "-"}
                    </span>

                    <span
                      className={`submission-status ${getVerdictClass(
                        submission.verdict
                      )}`}
                    >
                      {getVerdictIcon(submission.verdict)}
                      {submission.verdict || "Pending"}
                    </span>

                    <span>
                      {submission.execution_time_ms != null
                        ? `${submission.execution_time_ms} ms`
                        : "-"}
                    </span>

                    <span>{formatDate(submission.created_at)}</span>

                    <Link
                      to={`/submissions/${submission.id}`}
                      className="submission-details-link"
                    >
                      <Eye size={18} />
                      View
                    </Link>
                  </div>
                ))}
              </div>
            )}
          </>
        )}
      </div>
    </div>
  );
}

export default Submissions;
