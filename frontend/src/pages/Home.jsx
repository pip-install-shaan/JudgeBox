import { Link } from "react-router-dom";
import {
  Code2,
  Terminal,
  Trophy,
  ShieldCheck,
  ArrowRight,
  CheckCircle,
} from "lucide-react";

function Home() {
  return (
    <>

      <section className="hero">
        <div className="hero-content">
          <div className="hero-badge">
            <Code2 size={16} />
            Online Coding Judge
          </div>

          <h1>
            Code. Compile.
            <span> Conquer.</span>
          </h1>

          <p>
            Practice programming, solve challenging problems,
            and test your C/C++ solutions with JudgeBox.
            Your coding journey starts here.
          </p>

          <div className="hero-buttons">
            <Link to="/register" className="primary-btn">
              Start Coding <ArrowRight size={18} />
            </Link>

            <Link to="/login" className="secondary-btn">
              Login to Account
            </Link>
          </div>

          <div className="hero-features">
            <span><CheckCircle size={16} /> C/C++ Support</span>
            <span><CheckCircle size={16} /> Automated Judging</span>
            <span><CheckCircle size={16} /> Secure Execution</span>
          </div>
        </div>

        <div className="code-card">
          <div className="code-header">
            <div className="window-dots">
              <i></i><i></i><i></i>
            </div>
            <span>main.cpp</span>
            <Terminal size={17} />
          </div>

          <pre>
{`#include <iostream>
using namespace std;

int main() {
    cout << "Hello JudgeBox!";

    return 0;
}

// Ready to submit ✓`}
          </pre>

          <div className="code-status">
            <CheckCircle size={17} />
            Ready for submission
          </div>
        </div>
      </section>

      <section className="features-section">
        <div className="section-heading">
          <span>WHY JUDGEBOX?</span>
          <h2>Everything You Need to Code Better</h2>
          <p>A platform designed to help students improve their programming skills.</p>
        </div>

        <div className="feature-grid">
          <div className="feature-card">
            <Code2 size={30} />
            <h3>Problem Solving</h3>
            <p>Practice programming challenges and improve your logic.</p>
          </div>

          <div className="feature-card">
            <ShieldCheck size={30} />
            <h3>Secure Execution</h3>
            <p>Run submitted programs in a controlled execution environment.</p>
          </div>

          <div className="feature-card">
            <Trophy size={30} />
            <h3>Instant Results</h3>
            <p>Get automated judging results for your submissions.</p>
          </div>
        </div>
      </section>

      <footer>
        © 2026 JudgeBox. Built for programmers.
      </footer>
    </>
  );
}

export default Home;