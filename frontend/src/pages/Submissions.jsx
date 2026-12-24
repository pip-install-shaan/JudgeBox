
import { CheckCircle2, Clock, XCircle, FileCode2 } from "lucide-react";

const submissions = [
  {
    id: 1,
    problem: "Two Sum",
    language: "C++",
    status: "Accepted",
    time: "45 ms",
    memory: "8.2 MB",
    date: "Today",
  },
  {
    id: 2,
    problem: "Reverse a String",
    language: "C++",
    status: "Wrong Answer",
    time: "32 ms",
    memory: "7.8 MB",
    date: "Yesterday",
  },
  {
    id: 3,
    problem: "Binary Search",
    language: "C",
    status: "Pending",
    time: "-",
    memory: "-",
    date: "Yesterday",
  },
];

function Submissions() {
  return (
    <div className="platform-page">
      <div className="platform-container">
        <div className="page-heading">
          <div>
            <span className="eyebrow">YOUR CODING ACTIVITY</span>
            <h1>My Submissions</h1>
            <p>Review your previous code submissions and judging results.</p>
          </div>
          <FileCode2 size={42} className="heading-icon" />
        </div>

        <div className="submission-summary">
          <div>
            <span>Total Submissions</span>
            <h2>3</h2>
          </div>
          <div>
            <span>Accepted</span>
            <h2>1</h2>
          </div>
          <div>
            <span>Pending</span>
            <h2>1</h2>
          </div>
        </div>

        <div className="problem-table">
          <div className="submission-row submission-header">
            <span>Problem</span>
            <span>Language</span>
            <span>Status</span>
            <span>Runtime</span>
            <span>Memory</span>
            <span>Date</span>
          </div>

          {submissions.map((submission) => (
            <div className="submission-row" key={submission.id}>
              <strong>{submission.problem}</strong>
              <span>{submission.language}</span>
              <span className={`submission-status ${submission.status.toLowerCase().replace(" ", "-")}`}>
                {submission.status === "Accepted" && <CheckCircle2 size={16} />}
                {submission.status === "Wrong Answer" && <XCircle size={16} />}
                {submission.status === "Pending" && <Clock size={16} />}
                {submission.status}
              </span>
              <span>{submission.time}</span>
              <span>{submission.memory}</span>
              <span>{submission.date}</span>
            </div>
          ))}
        </div>

        <p className="demo-note">
          These are sample submissions for the frontend layout. Live submission
          history will be connected to the JudgeBox API later.
        </p>
      </div>
    </div>
  );
}

export default Submissions;
