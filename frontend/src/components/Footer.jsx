
import { Link } from "react-router-dom";
import { Code2 } from "lucide-react";

function Footer() {
  return (
    <footer className="app-footer">
      <div className="footer-container">
        <div className="footer-brand">
          <Link to="/" className="logo">
            <Code2 size={25} />
            <span>Judge<span className="logo-highlight">Box</span></span>
          </Link>
          <p>An online coding judge for programming students.</p>
        </div>

        <div className="footer-links">
          <Link to="/">Home</Link>
          <Link to="/problems">Problems</Link>
          <Link to="/submissions">Submissions</Link>
        </div>

        <div className="footer-bottom">
          © {new Date().getFullYear()} JudgeBox. Built for programmers.
        </div>
      </div>
    </footer>
  );
}

export default Footer;
