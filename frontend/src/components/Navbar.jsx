
import { Link, useLocation } from "react-router-dom";
import { Code2, LogIn, UserPlus } from "lucide-react";

function Navbar() {
  const location = useLocation();

  const navLinks = [
    { name: "Home", path: "/" },
    { name: "Problems", path: "/problems" },
    { name: "Submissions", path: "/submissions" },
  ];

  return (
    <nav className="navbar">
      <div className="nav-container">
        <Link to="/" className="logo">
          <Code2 size={30} />
          <span>
            Judge<span className="logo-highlight">Box</span>
          </span>
        </Link>

        <div className="nav-links">
          {navLinks.map((link) => (
            <Link
              key={link.path}
              to={link.path}
              className={location.pathname === link.path ? "active" : ""}
            >
              {link.name}
            </Link>
          ))}
        </div>

        <div className="nav-actions">
          <Link to="/login" className="login-btn">
            <LogIn size={17} /> Login
          </Link>

          <Link to="/register" className="register-btn">
            <UserPlus size={17} /> Get Started
          </Link>
        </div>
      </div>
    </nav>
  );
}

export default Navbar;
