
import {
  BrowserRouter,
  Routes,
  Route,
  Navigate,
  useLocation,
} from "react-router-dom";

import Navbar from "./components/Navbar";
import CreateProblem from "./pages/CreateProblem";
import Footer from "./components/Footer";
import Home from "./pages/Home";
import Login from "./pages/Login";
import Register from "./pages/Register";
import Dashboard from "./pages/Dashboard";
import Problems from "./pages/Problems";
import ProblemDetails from "./pages/ProblemDetails";
import SolveProblem from "./pages/SolveProblem";
import Submissions from "./pages/Submissions";
import SubmissionDetails from "./pages/SubmissionDetails";

function AppContent() {
  const location = useLocation();

  const showNavbar =
    ["/", "/problems", "/submissions", "/dashboard"].includes(
      location.pathname
    ) ||
    location.pathname.startsWith("/problems/") ||
    location.pathname.startsWith("/submissions/");

  return (
    <>
      {showNavbar && <Navbar />}

      <Routes>
        <Route path="/" element={<Home />} />

        <Route path="/problems" element={<Problems />} />
        <Route path="/problems/create" element={<CreateProblem />} />

        <Route
          path="/problems/:problemId"
          element={<ProblemDetails />}
        />

        <Route
          path="/problems/:problemId/solve"
          element={<SolveProblem />}
        />

        <Route path="/submissions" element={<Submissions />} />

        <Route
          path="/submissions/:submissionId"
          element={<SubmissionDetails />}
        />

        <Route path="/login" element={<Login />} />
        <Route path="/register" element={<Register />} />
        <Route path="/dashboard" element={<Dashboard />} />

        <Route path="*" element={<Navigate to="/" replace />} />
      </Routes>

      {showNavbar && <Footer />}
    </>
  );
}

function App() {
  return (
    <BrowserRouter>
      <AppContent />
    </BrowserRouter>
  );
}

export default App;
