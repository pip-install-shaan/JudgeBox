
import { Link, useLocation, useNavigate } from "react-router-dom";
import { Code2, LogIn, UserPlus, PlusCircle, LogOut } from "lucide-react";

function Navbar() {
  const location = useLocation();
  const navigate = useNavigate();
  const isAuthenticated = Boolean(localStorage.getItem("access_token"));

  const navLinks = [
    { name: "Home", path: "/" },
    { name: "Problems", path: "/problems" },
    { name: "Submissions", path: "/submissions" },
  ];

  const handleLogout = () => {
    localStorage.removeItem("access_token");
    navigate("/");
  };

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
          {isAuthenticated ? (
            <>
              <Link to="/problems/create" className="register-btn">
                <PlusCircle size={17} /> Create Problem
              </Link>

              <button onClick={handleLogout} className="login-btn">
                <LogOut size={17} /> Logout
              </button>
            </>
          ) : (
            <>
              <Link to="/login" className="login-btn">
                <LogIn size={17} /> Login
              </Link>

              <Link to="/register" className="register-btn">
                <UserPlus size={17} /> Get Started
              </Link>
            </>
          )}
        </div>
      </div>
    </nav>
  );
}

export default Navbar;
